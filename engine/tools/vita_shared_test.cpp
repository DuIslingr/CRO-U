// The Prequel Trilogy's vita/PCSG00457/ shared with the other ports (one game folder: an AppImage's, /Applications):
// a CRO Vita setup keeps CR1-U's, CR2-U's and CR3-U's folders and programs there, a copy that doesn't read leaves the
// one there before as it was, a setup cut short gives the carried parts back, and a PCSG00457/ without CRO in it isn't
// taken for CRO's copy. Synthetic files alone, in a temp folder; the setup answered as importCopy answers it (no windows)
#include "platform/setup.hpp"

#include <SDL3/SDL.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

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
    fs::remove_all(root, ec);
    std::printf("vita shared: %d problems\n", problems);
    return problems ? 1 : 0;
}
