#include "platform/paths.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <tuple>

namespace cr {

namespace {

constexpr const char* kProfile = "ChaosRingsOmegaHD"; // (the profile folder's name)

std::string withSlash(std::string p) {
    if (!p.empty() && p.back() != '/' && p.back() != '\\') p += '/';
    return p;
}

bool isDir(const std::string& p) {
    SDL_PathInfo info;
    return SDL_GetPathInfo(p.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY;
}

// A directory counts as game data if it has a known file from the original app.
bool looksLikeData(const std::string& dir) {
    SDL_PathInfo info;
    return SDL_GetPathInfo((dir + "sys.evt").c_str(), &info) && info.type == SDL_PATHTYPE_FILE;
}

// the folders in `dir` (each with its separator), sorted - not the setup's own unfinished ones: <name>.cro.part/ (an
// import still being copied, or cut short: its sys.evt there before the rest) and <name>.cro.old/ (the copy it replaces,
// set aside till the new one is in) - nor any port's, nor an earlier build's: whatever ends .part, .old (setup.hpp)
std::vector<std::string> subfolders(const std::string& dir) {
    std::vector<std::string> out;
    int count = 0;
    char** names = SDL_GlobDirectory(dir.c_str(), "*", 0, &count);
    for (int i = 0; names && i < count; ++i) {
        const std::string n = names[i];
        if (n.size() >= 5 && n.compare(n.size() - 5, 5, ".part") == 0) continue;
        if (n.size() > 4 && n.compare(n.size() - 4, 4, ".old") == 0) continue;
        if (isDir(dir + n)) out.push_back(withSlash(dir + n));
    }
    SDL_free(names);
    std::sort(out.begin(), out.end());
    return out;
}

// a game folder's iOS data: the folder itself, its data/ (the iPad's) or a dataHD/
std::string dataIn(const std::string& dir) {
    for (const char* sub : {"", "data/", "dataHD/"})
        if (looksLikeData(dir + sub)) return dir + sub;
    return {};
}

} // namespace

std::vector<std::string> gameFolders() {
    std::vector<std::string> out;
    if (const std::string launcher = launcherDataDir(); !launcher.empty()) { // (RecompLauncher's: its game/ alone - nothing beside the program)
        const std::string g = launcher + "game/";
        SDL_CreateDirectory(g.c_str());
        return {g};
    }
    auto add = [&](const std::string& p) {
        if (p.empty()) return;
        const std::string d = withSlash(p);
        if (std::find(out.begin(), out.end(), d) == out.end()) out.push_back(d);
    };
#ifdef SDL_PLATFORM_ANDROID
    if (const char* ext = SDL_GetAndroidExternalStoragePath()) add(ext);
#else
    const char* basePath = SDL_GetBasePath();
    const std::string base = basePath ? basePath : "";
#ifdef SDL_PLATFORM_LINUX
    if (const char* image = SDL_getenv("APPIMAGE")) add(std::string(image).substr(0, std::string(image).rfind('/') + 1));
#endif
#ifdef SDL_PLATFORM_MACOS
    if (const size_t app = base.rfind(".app/"); app != std::string::npos) add(base.substr(0, base.rfind('/', app) + 1));
#endif
#ifdef SDL_PLATFORM_IOS
    // (an iPhone's or iPad's: the app's Documents - Info.plist's UIFileSharingEnabled shows it in the Files app,
    // "On My iPhone > Chaos Rings Omega", and in Finder -, not the .app, which can't be written)
    if (const char* docs = SDL_GetUserFolder(SDL_FOLDER_DOCUMENTS)) add(docs);
#endif
    add(base);
    if (char* cwd = SDL_GetCurrentDirectory()) add(cwd), SDL_free(cwd);
    add(saveDir()); // (the profile folder: where the first start's setup copies the game when the game folder can't be written)
#endif
    return out;
}

std::vector<std::string> releaseFolders(const char* kind) {
    std::vector<std::string> out;
    for (const std::string& g : gameFolders()) {
        const std::string top = g + kind + "/";
        if (!isDir(top)) continue;
        out.push_back(top);
        for (const std::string& a : subfolders(top)) {
            out.push_back(a);
            for (const std::string& b : subfolders(a)) out.push_back(b);
        }
    }
    return out;
}

bool leftoverFolder(const std::string& name) {
    if (name.empty() || name[0] == '.') return true;
    std::string n = name;
    for (char& c : n) c = char(std::tolower(static_cast<unsigned char>(c)));
    return (n.size() > 5 && n.compare(n.size() - 5, 5, ".part") == 0) || (n.size() > 4 && n.compare(n.size() - 4, 4, ".old") == 0);
}

std::string findFanTranslation(const std::vector<std::string>& roots, bool& loose) {
    loose = false;
    for (const std::string& root : roots) {
        std::error_code ec;
        const std::filesystem::path r = std::filesystem::u8path(root);
        if (std::filesystem::is_regular_file(r, ec)) return loose = r.filename() == "sys.evt", root;
        std::vector<std::tuple<int, int, std::string>> hits; // (depth, archive?, path)
        std::filesystem::recursive_directory_iterator it(r, std::filesystem::directory_options::skip_permission_denied, ec), end;
        for (; it != end && !ec; it.increment(ec)) {
            if (it.depth() >= 5) it.disable_recursion_pending();
            const std::string f = it->path().filename().u8string();
            if (it->is_directory(ec)) { // (a setup's leftover - this port's or another's, a stale sys.evt in it -: not looked in)
                if (leftoverFolder(f)) it.disable_recursion_pending();
                continue;
            }
            if ((f == "sys.evt" || f == "cro.psarc") && it->is_regular_file(ec)) hits.push_back({it.depth(), f == "cro.psarc", it->path().u8string()});
        }
        std::sort(hits.begin(), hits.end());
        if (!hits.empty()) return loose = !std::get<1>(hits.front()), std::get<2>(hits.front());
    }
    return {};
}

std::string findDataDir(int argc, char** argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        if (std::strcmp(argv[i], "--data") == 0) {
            const std::string d = withSlash(argv[i + 1]);
            return looksLikeData(d) ? d : dataIn(d);
        }
    }
    if (const char* env = SDL_getenv("CR_DATA")) {
        const std::string d = dataIn(withSlash(env));
        if (!d.empty()) return d;
    }
    for (const std::string& r : releaseFolders("ios"))
        if (const std::string d = dataIn(r); !d.empty()) return d;
    { // (the profile folder's ios/: where the first start's setup unpacks an .ipa when the game folder can't be written)
        const std::string top = saveDir() + "ios/";
        if (isDir(top)) {
            std::vector<std::string> tries = {top};
            for (const std::string& a : subfolders(top)) {
                tries.push_back(a);
                for (const std::string& b : subfolders(a)) tries.push_back(b);
            }
            for (const std::string& t : tries)
                if (const std::string d = dataIn(t); !d.empty()) return d;
        }
    }
    // the older places: dataHD/ or data/ in a game folder, the .app there, an unpacked .ipa's Payload/
    for (const std::string& g : gameFolders()) {
        if (const std::string d = dataIn(g); !d.empty()) return d;
        std::vector<std::string> apps;
        for (const std::string& top : {g, g + "Payload/"})
            for (const std::string& s : subfolders(top))
                if (s.size() > 5 && s.compare(s.size() - 5, 5, ".app/") == 0) apps.push_back(s);
        for (const std::string& a : apps)
            if (const std::string d = dataIn(a); !d.empty()) return d;
    }
    return {};
}

std::string defaultDataDirHint() {
    const std::vector<std::string> g = gameFolders();
    return g.empty() ? std::string("ios/") : g.front() + "ios/";
}

std::string texturesFolder(const char* which) {
    const std::vector<std::string> g = gameFolders();
    return (g.empty() ? std::string() : g.front()) + "textures/" + which + "/";
}

std::string modelsFolder(const char* which) {
    const std::vector<std::string> g = gameFolders();
    return (g.empty() ? std::string() : g.front()) + "models/" + which + "/";
}

std::string launcherDataDir() {
    const char* d = SDL_getenv("RECOMPLAUNCHER_DATA");
    return d && *d ? withSlash(d) : std::string();
}

namespace {
UserDirChoice& userDirChoice() {
    static UserDirChoice c;
    return c;
}
std::string perUserDir() {
    char* pref = SDL_GetPrefPath("preservation", kProfile);
    std::string out = pref ? withSlash(pref) : std::string("./");
    SDL_free(pref);
    return out;
}
// user/ beside the program (an AppImage's: beside the .AppImage file - the image itself is read-only); "" where the
// port keeps its app folders (Android, iOS, a macOS .app)
std::string portableDir() {
#if defined(SDL_PLATFORM_ANDROID) || defined(SDL_PLATFORM_IOS) || defined(SDL_PLATFORM_MACOS)
    return {};
#else
#ifdef SDL_PLATFORM_LINUX
    if (const char* image = SDL_getenv("APPIMAGE"); image && *image) {
        const std::string i = image;
        return i.substr(0, i.rfind('/') + 1) + "user/";
    }
#endif
    const char* base = SDL_GetBasePath();
    return base && *base ? withSlash(base) + "user/" : std::string();
#endif
}
// a folder made (if need be) and written to: a probe file put and taken away
bool writableDir(const std::string& d) {
    if (!isDir(d) && !SDL_CreateDirectory(d.c_str())) return false;
    const std::string probe = d + ".write-test";
    SDL_IOStream* f = SDL_IOFromFile(probe.c_str(), "wb");
    if (!f) return false;
    SDL_CloseIO(f);
    SDL_RemovePath(probe.c_str());
    return true;
}
// the earlier per-user install's files copied (never moved) into a new portable folder: saves, settings.ini and the rest
// True when every file came across. `skip` (the destination itself, when it lies inside the source - a program
// kept in the per-user folder) isn't copied into itself over and over
bool copyTree(const std::string& from, const std::string& to, const std::string& skip) {
    int count = 0;
    char** names = SDL_GlobDirectory(from.c_str(), "*", 0, &count);
    bool all = names != nullptr;
    for (int k = 0; names && k < count; ++k) {
        const std::string src = from + names[k], dst = to + names[k];
        if (isDir(src)) {
            if (withSlash(src) == skip) continue;
            if (!isDir(dst) && !SDL_CreateDirectory(dst.c_str())) all = false;
            else if (!copyTree(withSlash(src), withSlash(dst), skip)) all = false;
        } else if (!SDL_CopyFile(src.c_str(), dst.c_str())) {
            SDL_Log("user folder: %s not copied: %s", src.c_str(), SDL_GetError());
            all = false;
        }
    }
    SDL_free(names);
    return all;
}
} // namespace

void setUserDirChoice(const UserDirChoice& c) { userDirChoice() = c; }

std::string saveDir() {
    if (const std::string launcher = launcherDataDir(); !launcher.empty()) return launcher;
    // (decided once a run: every file of the run in the same place)
    static const std::string chosen = [] {
        const UserDirChoice& c = userDirChoice();
        if (c.mode == UserDirChoice::Folder && !c.dir.empty()) {
            const std::string d = withSlash(c.dir);
            if (writableDir(d)) return d;
            SDL_Log("user folder: %s can't be written - the per-user folder instead", d.c_str());
            return perUserDir();
        }
        if (c.mode == UserDirChoice::PerUser) return perUserDir();
        // portable by default (the r/decomps standards): beside the program, where that can be written
        const std::string d = portableDir();
        if (d.empty()) return perUserDir();
        const bool had = isDir(d);
        if (!writableDir(d)) {
            if (c.mode == UserDirChoice::Portable) SDL_Log("user folder: %s can't be written - the per-user folder instead", d.c_str());
            return perUserDir();
        }
        // (a migration marked while it runs: one cut short - a failed copy, the program stopped - is taken up
        // again at the next start, and until it completes the per-user folder stays the one in use)
        const std::string marker = d + ".migrating";
        if (!had || SDL_GetPathInfo(marker.c_str(), nullptr)) { // (a first portable start: an earlier per-user install's saves and settings come along, copied)
            const std::string old = perUserDir();
            if (isDir(old) && old != d) {
                SDL_IOStream* m = SDL_IOFromFile(marker.c_str(), "wb");
                if (!m || !SDL_CloseIO(m)) { // (unmarked, a copy cut short would pass for a whole one next start)
                    SDL_Log("user folder: %s can't be marked (%s) - the per-user folder for now", marker.c_str(), SDL_GetError());
                    // (the folder this start made for it - empty - gone again: left, the next start would take it
                    // for one already set up and copy nothing)
                    if (!had && !SDL_RemovePath(d.c_str())) SDL_Log("user folder: %s not removed (%s)", d.c_str(), SDL_GetError());
                    return old;
                }
                if (!copyTree(old, d, d)) {
                    SDL_Log("user folder: %s not fully copied into %s - the per-user folder for now", old.c_str(), d.c_str());
                    return old;
                }
                SDL_Log("user folder: %s, the files of %s copied in", d.c_str(), old.c_str());
            }
            // (a marker left would copy the older per-user files over the portable folder's newer ones next start)
            if (!SDL_RemovePath(marker.c_str()) && SDL_GetPathInfo(marker.c_str(), nullptr)) {
                SDL_Log("user folder: %s can't be removed (%s) - the per-user folder for now", marker.c_str(), SDL_GetError());
                return isDir(old) ? old : perUserDir();
            }
        }
        return d;
    }();
    return chosen;
}

} // namespace cr
