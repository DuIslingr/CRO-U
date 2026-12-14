// The Prequel Trilogy's vita/PCSG00457/ shared with the other ports (one game folder: an AppImage's, /Applications):
// a CRO Vita setup keeps CR1-U's, CR2-U's and CR3-U's folders and programs there, a copy that doesn't read leaves the
// one there before as it was, a setup cut short gives the carried parts back, and a PCSG00457/ without CRO in it isn't
// taken for CRO's copy; the start's sweep and the records of files dropped in touch CRO's own names alone (setup.hpp),
// never the other ports'. Synthetic files alone, in a temp folder; the setup answered as importCopy answers it (no windows)
#include "platform/paths.hpp"
#include "platform/setup.hpp"

#include <SDL3/SDL.h>

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

namespace {
// a zip of `files` (name, contents), stored - as an .apks / .xapk is one
std::string zipOf(const std::vector<std::pair<std::string, std::string>>& files) {
    const auto crc32 = [](const std::string& d) {
        uint32_t c = 0xffffffffu;
        for (unsigned char b : d) {
            c ^= b;
            for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xedb88320u & (0u - (c & 1u)));
        }
        return ~c;
    };
    std::string out, dir;
    const auto le = [](std::string& s, uint32_t v, int n) {
        for (int k = 0; k < n; ++k) s += char((v >> (8 * k)) & 0xff);
    };
    for (const auto& [name, data] : files) {
        const uint32_t at = uint32_t(out.size()), crc = crc32(data), size = uint32_t(data.size());
        le(out, 0x04034b50, 4), le(out, 20, 2), le(out, 0, 2), le(out, 0, 2), le(out, 0, 4), le(out, crc, 4), le(out, size, 4), le(out, size, 4);
        le(out, uint32_t(name.size()), 2), le(out, 0, 2), out += name + data;
        le(dir, 0x02014b50, 4), le(dir, 20, 2), le(dir, 20, 2), le(dir, 0, 2), le(dir, 0, 2), le(dir, 0, 4), le(dir, crc, 4), le(dir, size, 4);
        le(dir, size, 4), le(dir, uint32_t(name.size()), 2), le(dir, 0, 2), le(dir, 0, 2), le(dir, 0, 2), le(dir, 0, 2), le(dir, 0, 4), le(dir, at, 4);
        dir += name;
    }
    const uint32_t at = uint32_t(out.size());
    out += dir;
    le(out, 0x06054b50, 4), le(out, 0, 2), le(out, 0, 2), le(out, uint32_t(files.size()), 2), le(out, uint32_t(files.size()), 2);
    le(out, uint32_t(dir.size()), 4), le(out, at, 4), le(out, 0, 2);
    return out;
}
} // namespace

int main() {
    namespace fs = std::filesystem;
    int problems = 0;
    auto check = [&](bool ok, const char* what) {
        if (!ok) ++problems, std::printf("vita shared FAILED: %s\n", what);
    };
    std::error_code ec;
    const fs::path root = fs::temp_directory_path() / ("cr-vita-shared-" + std::to_string(SDL_GetTicksNS()));
    const std::string game = (root / "game").u8string() + "/", v = game + "vita/", t = v + "PCSG00457/";
    const auto put = [&](const std::string& path) { // (by the path as the filesystem takes it: a UTF-8 temp folder on Windows)
        fs::create_directories(fs::u8path(path).parent_path(), ec);
        std::ofstream f(fs::u8path(path), std::ios::binary);
        f << 'x';
        if (!f) ++problems, std::printf("vita shared FAILED: fixture %s not written\n", path.c_str());
    };
    const auto has = [](const std::string& path) {
        std::error_code e;
        return fs::exists(fs::symlink_status(fs::u8path(path), e));
    };
    cr::SetupGame g; // (CRO-U's, as main.cpp's crSetupGame: the Vita copy alone)
    g.title = "Chaos Rings Omega", g.port = "CRO-U", g.vitaId = "PCSG00499", g.trilogyDir = "CRO", g.trilogyAddon = "DIESELOM00ADDCON";
    g.iosOk = g.androidOk = [](const std::string&) { return false; };
    g.vitaOk = [](const std::string& p) {
        for (const char* rel : {"CRO/resources/cro.psarc", "resources/cro.psarc", "cro.psarc"})
            if (SDL_GetPathInfo((p + rel).c_str(), nullptr)) return true;
        return false;
    };
    auto import = [&](const std::string& dump) {
        cr::SetupResult out;
        std::string why;
        bool notACopy = false;
        const bool ok = cr::importCopy(g, dump, game, out, why, notACopy, {});
        return ok ? out.vita : std::string();
    };
    const auto listed = [&](const char* entries) { // (the carry's list, as a setup writes it before its first move)
        std::ofstream f(fs::u8path(v + "PCSG00457.carried"), std::ios::binary);
        f << entries;
    };
    const auto others = [&] {
        return has(t + "CR1/marker.txt") && has(t + "CR1.self") && has(t + "CR1.elf") && has(t + "CR2/marker.txt") && has(t + "CR3.self");
    };
    // the other ports' copies, and CRO's older one, in the shared trilogy folder
    for (const char* f : {"CR1/marker.txt", "CR1.self", "CR1.elf", "CR2/marker.txt", "CR3.self", "CRO/old.txt", "sce_sys/old.txt"}) put(t + f);
    // a decrypted trilogy dump: CRO with other games in it too
    const std::string dump = (root / "dump").u8string() + "/", d = dump + "app/PCSG00457/";
    for (const char* f : {"CRO/resources/cro.psarc", "CRO.self", "CR1/dump.txt", "CR2.elf", "sce_sys/param.sfo"}) put(d + f);
    check(import(dump) == t + "CRO/", "the Vita setup from the dump, this game's folder in the trilogy's");
    check(has(t + "CRO/resources/cro.psarc") && !has(t + "CRO/old.txt"), "CRO's own copy replaced");
    check(others(), "CR1's, CR2's and CR3's folders and programs kept");
    check(!has(t + "CR1/dump.txt") && !has(t + "CR2.elf"), "the dump's other games not copied in");
    check(!has(v + "PCSG00457.part") && !has(v + "PCSG00457.old"), "nothing staged left");
    // a copy that doesn't read (CRO's folder without its data; the add-on found beside it): the one there kept
    const std::string bad = (root / "bad").u8string() + "/";
    put(bad + "app/PCSG00457/CRO/broken.txt"), put(bad + "addcont/PCSG00457/DIESELOM00ADDCON/CRO/more.txt");
    check(import(bad).empty(), "a copy that doesn't read refused");
    check(has(t + "CRO/resources/cro.psarc") && !has(t + "CRO/broken.txt") && others(), "the copy there before kept, the others too");
    check(!has(v + "PCSG00457.part") && !has(v + "PCSG00457.old"), "nothing staged left after the refusal");
    // a setup cut short with the others carried into its staged copy: put back (vitaUncarry, as --prepare does)
    fs::create_directories(fs::u8path(v + "PCSG00457.part"), ec);
    listed("CR1\n"), fs::rename(fs::u8path(t + "CR1"), fs::u8path(v + "PCSG00457.part/CR1"), ec);
    check(cr::vitaUncarry(g, game) && has(t + "CR1/marker.txt"), "carried parts put back");
    check(!has(v + "PCSG00457.carried"), "the carry's list gone once they are back");
    // ... and by the next setup itself, before it sweeps the .part
    listed("CR2\n"), fs::rename(fs::u8path(t + "CR2"), fs::u8path(v + "PCSG00457.part/CR2"), ec);
    check(import(dump) == t + "CRO/" && others(), "the next setup puts them back first");
    check(!has(v + "PCSG00457.carried"), "no list left after a setup");
    // cut short between publishDir's two renames: the copy there aside as PCSG00457.old, the others in the .part
    fs::create_directories(fs::u8path(v + "PCSG00457.part"), ec);
    listed("CR1.self\n"), fs::rename(fs::u8path(t + "CR1.self"), fs::u8path(v + "PCSG00457.part/CR1.self"), ec);
    fs::rename(fs::u8path(t), fs::u8path(v + "PCSG00457.old"), ec);
    check(cr::vitaUncarry(g, game) && has(v + "PCSG00457.old/CR1.self"), "carried parts back into the copy set aside");
    check(import(dump) == t + "CRO/" && others() && !has(v + "PCSG00457.old"), "the copy set aside put back, then replaced");
    // CRO's setup cut short - CR1's parts carried into its staged copy, its new CRO beside them - and CR1-U's recovery
    // running first: every carried part goes back, not only the games other than CR1 (CR1's own would go with the .part)
    fs::create_directories(fs::u8path(v + "PCSG00457.part/CRO/resources"), ec);
    put(v + "PCSG00457.part/CRO/resources/cro.psarc");
    listed("CR1\nCR1.self\n");
    fs::rename(fs::u8path(t + "CR1"), fs::u8path(v + "PCSG00457.part/CR1"), ec);
    fs::rename(fs::u8path(t + "CR1.self"), fs::u8path(v + "PCSG00457.part/CR1.self"), ec);
    cr::SetupGame g1 = g;
    g1.port = "CR1-U", g1.trilogyDir = "CR1";
    check(cr::vitaUncarry(g1, game) && others() && has(t + "CRO/resources/cro.psarc"), "another port's recovery puts this one's carried parts back");
    fs::remove_all(fs::u8path(v + "PCSG00457.part"), ec);
    // cut short before any carry (mid-copy): no list - its staged copy, partial perhaps, is never put in place, even
    // where that game has none (CR2 here, as CR2-U's first setup would leave it)
    put(v + "PCSG00457.part/CR2.self"); // (CR2's own program, staged - none in place yet)
    fs::remove(fs::u8path(t + "CR3.self"), ec);
    put(v + "PCSG00457.part/CR3.self");
    check(cr::vitaUncarry(g1, game) && !has(t + "CR2.self") && !has(t + "CR3.self"), "an unlisted staged copy left out of place");
    fs::remove_all(fs::u8path(v + "PCSG00457.part"), ec), put(t + "CR3.self");
    // a list an earlier run couldn't remove, and a setup with nothing to carry: that list gone before it runs on
    {
        const std::string empty = (root / "solo").u8string() + "/", sv = empty + "vita/";
        put(sv + "PCSG00457.carried");
        cr::SetupResult out;
        std::string why;
        bool notACopy = false;
        cr::importCopy(g, dump, empty, out, why, notACopy, {});
        check(!has(sv + "PCSG00457.carried"), "a stale list cleared by a setup with nothing to carry");
    }
    // a list there that can't be read (a folder in its place here): what was carried unknown - the .part and the list
    // kept, not dropped; the next setup stops before them
    fs::create_directories(fs::u8path(v + "PCSG00457.carried"), ec), fs::create_directories(fs::u8path(v + "PCSG00457.part"), ec);
    fs::rename(fs::u8path(t + "CR1"), fs::u8path(v + "PCSG00457.part/CR1"), ec);
    check(!cr::vitaUncarry(g, game) && has(v + "PCSG00457.part/CR1/marker.txt") && has(v + "PCSG00457.carried"),
          "an unreadable list: the .part kept");
    check(import(dump).empty() && has(v + "PCSG00457.part/CR1/marker.txt") && has(t + "CRO/resources/cro.psarc"),
          "an unreadable list: the next setup stops before it");
    fs::remove_all(fs::u8path(v + "PCSG00457.carried"), ec), listed("CR1\n");
    // another port's setup in the shared folder now (its lock held): its .part no leftover - kept, and no setup here
    {
        const cr::FileLock busy(v + "PCSG00457.lock");
        check(busy.held, "the shared folder's lock taken");
        check(!cr::vitaUncarry(g, game) && has(v + "PCSG00457.part/CR1/marker.txt"), "a running setup's .part left to it");
        check(import(dump).empty() && has(v + "PCSG00457.part/CR1/marker.txt"), "no setup while another port's runs");
    }
    check(cr::vitaUncarry(g, game) && has(t + "CR1/marker.txt") && !has(v + "PCSG00457.carried"), "once it is done, recovered");
    fs::remove_all(fs::u8path(v + "PCSG00457.part"), ec); // (the start's sweep's part)
    // whose copy vita/ holds
    const std::string other = (root / "other").u8string() + "/";
    check(!cr::vitaHoldsCopy(g, other), "no vita/: none");
    put(other + "vita/PCSG00457/CR1/marker.txt"), put(other + "vita/.unpacked");
    check(!cr::vitaHoldsCopy(g, other), "the other games' trilogy folder isn't CRO's copy");
    put(other + "vita/PCSG00457.lock"), put(other + "vita/PCSG00457.carried"), put(other + "vita/PCSG00457.part/CR1.self");
    check(!cr::vitaHoldsCopy(g, other), "the shared lock, a carry list or a staged copy beside it isn't CRO's copy either");
    put(other + "vita/PCSG00457.old/CR2/marker.txt");
    check(!cr::vitaHoldsCopy(g, other), "nor the other games' folder set aside as .old");
    put(other + "vita/PCSG00457.old/CRO.self");
    check(cr::vitaHoldsCopy(g, other), "a .old with CRO in it is");
    fs::remove_all(fs::u8path(other + "vita/PCSG00457.old"), ec);
    fs::remove(fs::u8path(other + "vita/PCSG00457.carried"), ec), fs::remove_all(fs::u8path(other + "vita/PCSG00457.part"), ec);
    put(other + "vita/PCSG00457/CRO.self");
    check(cr::vitaHoldsCopy(g, other), "with CRO's program in it, it is");
    fs::remove(fs::u8path(other + "vita/PCSG00457/CRO.self"), ec), put(other + "vita/PCSG00499/eboot.bin");
    check(cr::vitaHoldsCopy(g, other), "CRO's own release beside it");
    check(cr::vitaHoldsCopy(g, game), "this game's copy");
    fs::remove(fs::u8path(other + "vita/PCSG00499/eboot.bin"), ec), fs::remove(fs::u8path(other + "vita/PCSG00499"), ec);
    put(other + "vita/PCSG00502.part/eboot.bin"), put(other + "vita/PCSG00502.cr3.old/eboot.bin");
    check(!cr::vitaHoldsCopy(g, other), "another port's staged or set-aside copy isn't CRO's");
    put(other + "vita/PCSG00499.cro.part/eboot.bin");
    check(!cr::vitaHoldsCopy(g, other), "nor CRO's own staged one");
    put(other + "vita/PCSG00499.cro.old/eboot.bin");
    check(cr::vitaHoldsCopy(g, other), "CRO's copy set aside is");

    // the start's sweep (setup.hpp's names) in a game folder the other ports share: their leftovers - and an earlier
    // build's untagged ones that could be theirs - left as they are; CRO's own, tagged or of a name only CRO's, cleaned
    {
        g.iosApp = "ChaosRingsOmega", g.package = "com.square_enix.chaosringsomega.googleplay";
        const std::string s = (root / "swept").u8string() + "/";
        const std::string obb = "main.110.com.square_enix.chaosringsomega.googleplay.obb";
        const char* const theirs[] = {".picked/picked1.ipa", "ios/ChaosRings.app.part/x", "ios/ChaosRings.app.old/x", "ios/ChaosRingsHD.app.cr1.part/x",
                                      "ios/.unpacked", "android/base.apk.part", "android/base.apk.old/x", "android/main.1.com.square_enix.chaosrings2.obb.part",
                                      "vita/.unpack/x", "vita/.addon.part/x", "vita/.unpacked", "vita/PCSG00502.part/x", "vita/PCSG00502.old/x",
                                      "vita/PCSG00502.cr3.old/x", "translation/en.part/x", "translation/en.old/x", "translation/.unpack/x",
                                      "translation/.unpacked", "translation/PCSG00502.cr3.part/x"};
        for (const char* f : theirs) put(s + f);
        const std::string mine[] = {".cro.picked", "ios/ChaosRingsOmegaHDeng.app.cro.part", "ios/ChaosRingsOmegaHDeng.app.part",
                                    "android/" + obb + ".cro.part", "android/com.square_enix.chaosringsomega.googleplay.apk.part", "vita/.cro.unpack",
                                    "vita/.cro.addon.part", "vita/PCSG00499.cro.part", "vita/PCSG00499.part", "translation/.cro.unpack",
                                    "translation/en.cro.part", "translation/PCSG00499.part"};
        for (const std::string& f : mine) put(s + f + "/x");
        // (set aside: put back where nothing took the place - a folder, android/'s file -, else gone)
        put(s + "vita/PCSG00499.cro.old/eboot.bin"), put(s + "translation/en/new.txt"), put(s + "translation/en.cro.old/old.txt");
        put(s + "android/" + obb + ".cro.old"), put(s + "ios/ChaosRingsOmegaHDeng.app.old/old.txt");
        put(s + "vita/.cro.unpacked"), put(s + "ios/.cro.unpacked"); // (records: kept)
        cr::sweepLeftovers(g, s);
        bool kept = true;
        for (const char* f : theirs) kept = kept && has(s + f);
        check(kept, "the other ports' leftovers, and untagged ones that could be theirs, kept");
        bool gone = true;
        for (const std::string& f : mine) gone = gone && !has(s + f);
        check(gone, "CRO's own leftovers swept, tagged and an earlier build's of CRO's names");
        check(has(s + "vita/PCSG00499/eboot.bin") && !has(s + "vita/PCSG00499.cro.old"), "CRO's copy set aside put back");
        check(has(s + "translation/en/new.txt") && !has(s + "translation/en/old.txt") && !has(s + "translation/en.cro.old"),
              "one set aside beside its new copy gone");
        check(has(s + "android/" + obb) && !has(s + "android/" + obb + ".cro.old"), "android/'s file set aside put back");
        check(has(s + "ios/ChaosRingsOmegaHDeng.app/old.txt"), "an earlier build's untagged one of CRO's app put back");
        check(has(s + "vita/.cro.unpacked") && has(s + "ios/.cro.unpacked"), "the records kept");
        // the trilogy's shared PCSG00457.part / .old: as ever - swept, put back -, but not while another port's setup holds it
        put(s + "vita/PCSG00457.part/CR1.self"), put(s + "vita/PCSG00457.old/CR1/marker.txt");
        {
            const cr::FileLock busy(s + "vita/PCSG00457.lock");
            cr::sweepLeftovers(g, s);
            check(has(s + "vita/PCSG00457.part/CR1.self") && has(s + "vita/PCSG00457.old/CR1/marker.txt"), "a running setup's trilogy files left to it");
        }
        cr::sweepLeftovers(g, s);
        check(!has(s + "vita/PCSG00457.part") && has(s + "vita/PCSG00457/CR1/marker.txt") && !has(s + "vita/PCSG00457.old"),
              "the trilogy's .part swept, its .old put back");
    }

    // the records of files dropped in: this port's own (.cro.unpacked); the untagged .unpacked - any port's - honoured
    // alone where CRO's copy of that kind is in place, never written
    {
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen"); // (the progress window: none to be seen)
        const std::string s = (root / "records").u8string() + "/";
        const auto text = [](const std::string& path) {
            std::ifstream f(fs::u8path(path), std::ios::binary);
            return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
        };
        const auto write = [&](const std::string& path, const std::string& body) { // (bytes as they are: a zip has NULs)
            fs::create_directories(fs::u8path(path).parent_path(), ec);
            std::ofstream(fs::u8path(path), std::ios::binary) << body;
        };
        // (CR2-U listed CR1's .ipa - or this one's - as not its game: no CRO copy here, so it is looked at once more)
        put(s + "ios/other.ipa"), write(s + "ios/.unpacked", "other.ipa 1\n");
        check(!cr::installDroppedIpa(g, s, true), "a .ipa that isn't CRO's not put in");
        check(text(s + "ios/.cro.unpacked") == "other.ipa 1\n", "another port's record ignored with no copy in place: tried, listed in CRO's own");
        check(text(s + "ios/.unpacked") == "other.ipa 1\n", "the untagged record left as it was");
        cr::installDroppedIpa(g, s, true);
        check(text(s + "ios/.cro.unpacked") == "other.ipa 1\n", "tried once");
#ifdef CR_HAVE_LIBARCHIVE
        g.patchOk = [](const std::string& p) { return SDL_GetPathInfo((p + "sys.evt").c_str(), nullptr); };
        put(s + "translation/old.zip"), write(s + "translation/.unpacked", "old.zip 1\n");
        put(s + "translation/en.cro.part/sys.evt"); // (a staged one: no translation in place)
        cr::installDroppedPatch(g, s, true);
        check(text(s + "translation/.cro.unpacked") == "old.zip 1\n", "no translation in place: an archive another build listed tried");
        fs::remove(fs::u8path(s + "translation/.cro.unpacked"), ec);
        put(s + "translation/en/sys.evt"); // (CRO's translation in place)
        check(!cr::installDroppedPatch(g, s, true) && !has(s + "translation/.cro.unpacked"),
              "an earlier build's record honoured with CRO's translation in place: not unpacked again");
        put(s + "translation/new.zip");
        cr::installDroppedPatch(g, s, true);
        check(text(s + "translation/.cro.unpacked") == "new.zip 1\n" && text(s + "translation/.unpacked") == "old.zip 1\n",
              "one not listed tried, listed in CRO's own record alone");
        g.patchOk = nullptr;
#endif
        // (a dropped bundle not shown to be CRO's - another game's .apks, its base.apk any game's name -: nothing of it
        // unpacked over CRO's own, listed so it isn't tried again)
        const std::string a = s + "android/";
        write(a + "base.apk", "MINE");
        const std::string other = zipOf({{"base.apk", "OTHER"}, {"meta.sai_v2.json", "{\"package\":\"com.square_enix.chaosrings2\"}"}});
        write(a + "other.apks", other);
        check(!cr::installDroppedAndroid(g, s, true), "another game's bundle not put in");
        check(text(a + "base.apk") == "MINE" && !has(a + "base.apk.cro.old") && !has(a + ".cro.unpack"), "nothing of it written over CRO's");
        check(text(a + ".cro.unpacked") == "other.apks " + std::to_string(other.size()) + "\n", "listed: not tried again");
        // (one whose metadata names CRO's package: unpacked)
        const std::string mine = zipOf({{"base.apk", "NEW"}, {"meta.sai_v2.json", "{\"package\":\"com.square_enix.chaosringsomega.googleplay\"}"}});
        write(a + "mine.apks", mine);
        cr::installDroppedAndroid(g, s, true);
        check(text(a + "com.square_enix.chaosringsomega.googleplay.base.apk") == "NEW" && text(a + "base.apk") == "MINE" &&
                  !has(a + ".cro.unpack"), "a bundle its metadata names as CRO's unpacked, its APK under the package's name");
    }

    // the fan translation found in translation/: never in a setup's leftover folder (hidden, .part, .old - any port's),
    // a stale sys.evt there shallower than the one in place
    {
        const std::string t = (root / "fan").u8string() + "/translation/";
        for (const char* f : {".unpack/sys.evt", ".cro.unpack/x/sys.evt", "en.part/sys.evt", "en.old/sys.evt", "en.cro.old/cro.psarc"}) put(t + f);
        put(t + "en/CRO/resources/cro.psarc");
        bool loose = true;
        // (as paths: Windows gives the folders below the root with its own separator)
        const auto same = [](const std::string& x, const std::string& y) { return fs::u8path(x).lexically_normal() == fs::u8path(y).lexically_normal(); };
        check(same(cr::findFanTranslation({t}, loose), t + "en/CRO/resources/cro.psarc") && !loose, "the translation in place, not a leftover's");
        put(t + "es/sys.evt");
        check(same(cr::findFanTranslation({t}, loose), t + "es/sys.evt") && loose, "a language's folder of loose files found");
        check(!cr::leftoverFolder("en") && !cr::leftoverFolder("pt-BR") && cr::leftoverFolder("es.PART") && cr::leftoverFolder(".unpack"),
              "leftover folders told apart");
    }

    // the sweep's backups: a file one (android/'s, one of a set) rolled back over the new; a <name>.cro.old/ an earlier
    // sweep - or another port's - put back as <name>.cro/: renamed back where nothing took its place, else left
    {
        const std::string s = (root / "aside").u8string() + "/";
        const std::string obb = s + "android/main.110.com.square_enix.chaosringsomega.googleplay.obb";
        const auto text = [](const std::string& path) {
            std::ifstream f(fs::u8path(path), std::ios::binary);
            return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
        };
        put(obb), fs::create_directories(fs::u8path(s + "android"), ec);
        std::ofstream(fs::u8path(obb + ".cro.old"), std::ios::binary) << "ORIG";
        put(s + "vita/PCSG00499.cro/eboot.bin"), put(s + "translation/en.cro/sys.evt");
        put(s + "ios/ChaosRingsOmegaHDeng.app/new.txt"), put(s + "ios/ChaosRingsOmegaHDeng.app.cro/old.txt");
        put(s + "android/base.apk.cro/x"), put(s + "vita/notes.cro");
        cr::sweepLeftovers(g, s);
        check(text(obb) == "ORIG" && !has(obb + ".cro.old"), "a file set aside rolled back over the new");
        check(has(s + "vita/PCSG00499/eboot.bin") && !has(s + "vita/PCSG00499.cro") && has(s + "translation/en/sys.evt"),
              "a <name>.cro/ an older sweep left renamed back");
        check(has(s + "ios/ChaosRingsOmegaHDeng.app/new.txt") && has(s + "ios/ChaosRingsOmegaHDeng.app.cro/old.txt"),
              "one whose name is taken left as it is");
        check(has(s + "android/base.apk.cro/x") && has(s + "vita/notes.cro"), "android/'s, and a file, not taken for one");
    }
    fs::remove_all(root, ec);
    std::printf("vita shared: %d problems\n", problems);
    return problems ? 1 : 0;
}
