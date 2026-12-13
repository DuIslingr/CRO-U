#include "game/save.hpp"
#include "game/shop.hpp"
#include "game/stage_tables.hpp"
#include "platform/atomic_file.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <sstream>

#include "game/genes.hpp"

namespace cr {

bool writeSave(const std::string& path, const SaveData& s) {
    std::ostringstream o;
    o.precision(9);
    o << "CRSAVE 1\n";
    o << "area " << s.area << "\nmap " << s.map << "\npos " << s.pos[0] << ' ' << s.pos[1] << ' ' << s.pos[2]
      << "\nyaw " << s.yaw << "\nleader " << s.leader << "\nplay " << s.playSeconds << "\nsaved " << s.savedAt << '\n';
    bool anyPlace = false;
    for (const SaveData::Place& p : s.places) anyPlace |= p.has;
    for (int sc = 0; sc < kScenarios && anyPlace; ++sc) { // (none set: the lines above are the one place, as the reader takes them)
        const SaveData::Place& p = s.places[size_t(sc)];
        o << "place " << sc << ' ' << int(p.has) << ' ' << p.area << ' ' << p.map << ' ' << p.pos[0] << ' ' << p.pos[1] << ' '
          << p.pos[2] << ' ' << p.yaw << ' ' << p.leader << ' ' << p.playSeconds << ' ' << p.savedAt << '\n';
    }
    o << "wornbag 1\n";
    if (s.game.scenarioGenes) o << "scenario_genes 1\n";
    o << "flags";
    char hex[16];
    for (uint32_t w : s.game.flags) {
        std::snprintf(hex, sizeof hex, " %08x", w);
        o << hex;
    }
    // Sorted, so the same state always writes the same file
    o << "\nvars";
    std::map<int, int32_t> vars(s.game.vars.begin(), s.game.vars.end());
    for (auto& [k, v] : vars) o << ' ' << k << '=' << v;
    o << "\nitems";
    std::map<int, int> items(s.game.items.begin(), s.game.items.end());
    for (auto& [k, v] : items) o << ' ' << k << '=' << v;
    o << "\noz " << s.game.oz;
    o << "\nscenario " << s.game.scenario << ' ' << s.game.pairs[0][0] << ' ' << s.game.pairs[0][1] << ' '
      << s.game.pairs[1][0] << ' ' << s.game.pairs[1][1] << ' ' << s.game.leaders[0] << ' ' << s.game.leaders[1] << ' '
      << s.game.otherOz << ' ' << s.game.bands[0] << ' ' << s.game.bands[1];
    o << "\notherbag";
    std::map<int, int> other(s.game.otherBag.begin(), s.game.otherBag.end());
    for (auto& [k, v] : other) o << ' ' << k << '=' << v;
    for (int c = 0; c < kCharacters; ++c) { // party c level exp hp mp weapon armor jewel
        const PartyMember& m = s.game.party[size_t(c)];
        o << "\nparty " << c << ' ' << m.level << ' ' << m.exp << ' ' << m.hp << ' ' << m.mp << ' ' << m.equip[0] << ' '
          << m.equip[1] << ' ' << m.equip[2] << ' ' << m.seeds[0] << ' ' << m.seeds[1] << ' ' << m.seeds[2] << ' '
          << m.seeds[3] << ' ' << m.genes[0] << ' ' << m.genes[1] << ' ' << m.genes[2] << ' ' << m.genes[3];
        for (int b : m.boosts) o << ' ' << b;
        o << ' ' << m.start;
    }
    o << "\nnoencounters";
    for (bool b : s.game.noEncounters) o << ' ' << int(b);
    o << "\nwalkexp";
    for (int e : s.game.walkExp) o << ' ' << e;
    o << "\nboxes"; // (each box once: older saves may list one many times)
    std::vector<int> boxes = s.game.openedBoxes;
    std::sort(boxes.begin(), boxes.end());
    boxes.erase(std::unique(boxes.begin(), boxes.end()), boxes.end());
    for (int b : boxes) o << ' ' << b;
    for (int sc = 0; sc < kScenarios; ++sc) {
        o << "\ntreasure " << sc;
        for (const auto& e : s.game.treasure[size_t(sc)]) o << ' ' << e[0] << ' ' << e[1];
    }
    o << '\n';
    const std::string text = o.str();
    return crstorage::replaceFile(path, text);
}

bool readSave(const std::string& path, SaveData& s, std::string* error) {
    auto fail = [&](const char* why) {
        if (error) *error = why;
        return false;
    };
    size_t size = 0;
    char* data = static_cast<char*>(SDL_LoadFile(path.c_str(), &size));
    if (!data) return fail("no save");
    const bool lastLineWhole = size > 0 && data[size - 1] == '\n';
    std::istringstream in(std::string(data, size));
    SDL_free(data);
    std::string magic;
    int version = 0;
    in >> magic >> version;
    if (magic != "CRSAVE" || version != 1) return fail("not a save (or a newer version)");
    SaveData out;
    out.game.wornInBag = false; // until its line says so
    std::string line;
    std::getline(in, line);
    int parts = 0, placeLines = 0;
    std::array<bool, kCharacters> partyRead{};                      // records whose line parsed
    std::array<std::array<bool, 4>, kCharacters> genesMissing{};    // (older saves end before the plates)
    while (std::getline(in, line)) {
        std::istringstream l(line);
        std::string key;
        l >> key;
        parts += key == "flags" || key == "vars" || key == "items" || key == "oz" || key == "noencounters" || key == "walkexp";
        if (key == "area") l >> out.area;
        else if (key == "map") l >> out.map;
        else if (key == "pos") l >> out.pos[0] >> out.pos[1] >> out.pos[2];
        else if (key == "yaw") l >> out.yaw;
        else if (key == "leader") l >> out.leader;
        else if (key == "play") l >> out.playSeconds;
        else if (key == "saved") l >> out.savedAt;
        else if (key == "place") {
            int sc = -1, has = 0;
            SaveData::Place p;
            if (l >> sc >> has >> p.area >> p.map >> p.pos[0] >> p.pos[1] >> p.pos[2] >> p.yaw >> p.leader >> p.playSeconds >> p.savedAt &&
                sc >= 0 && sc < kScenarios) {
                p.has = has != 0 && p.area >= 0 && p.area < kNumAreas && p.map >= 0 && p.map < kNumMaps;
                p.leader = std::clamp(p.leader, 0, 3);
                out.places[size_t(sc)] = p;
                ++placeLines;
            }
        }
        else if (key == "oz") l >> out.game.oz;
        else if (key == "scenario") {
            GameState& g = out.game;
            l >> g.scenario >> g.pairs[0][0] >> g.pairs[0][1] >> g.pairs[1][0] >> g.pairs[1][1] >> g.leaders[0] >> g.leaders[1] >>
                g.otherOz;
            for (int& b : g.bands)
                if (!(l >> b)) b = 0;
                else b = std::clamp(b, 0, 19);
            g.scenario = std::clamp(g.scenario, 0, kScenarios - 1);
            for (auto& pr : g.pairs)
                for (int& c : pr) c = std::clamp(c, -1, kCharacters - 1);
            for (int& c : g.leaders) c = std::clamp(c, 0, 3);
            g.otherOz = std::clamp(g.otherOz, 0, 9999999);
        }
        else if (key == "party") {
            int c = -1;
            PartyMember m;
            if (l >> c >> m.level >> m.exp >> m.hp >> m.mp >> m.equip[0] >> m.equip[1] >> m.equip[2] && c >= 0 &&
                c < kCharacters) {
                // (far past any game's, so a damaged number can't overflow the sums it goes into)
                m.level = std::clamp(m.level, 1, kMaxLevel);
                m.exp = std::clamp(m.exp, 0, 99999999);
                m.hp = std::clamp(m.hp, -1, 9999999), m.mp = std::clamp(m.mp, -1, 9999999); // (-1: full)
                for (int& e : m.equip)
                    if (e < 0 || e > 9999) e = 0;
                for (int& sd : m.seeds) // seed points and gene plates (older saves end before them)
                    if (!(l >> sd)) sd = 0;
                    else sd = std::clamp(sd, 0, kMaxSeedPoints);
                genesMissing[size_t(c)] = {}; // (a later record of the same member stands on its own plates)
                for (int k = 0; k < 4; ++k) // (missing: the record's start plates, filled in below for its scenario)
                    if (!(l >> m.genes[k])) m.genes[k] = 0, genesMissing[size_t(c)][size_t(k)] = true;
                    else if (m.genes[k] < 0 || m.genes[k] > 9999) m.genes[k] = 0;
                for (int& b : m.boosts)
                    if (!(l >> b)) b = 0;
                    else b = std::clamp(b, -9999999, 9999999);
                if (!(l >> m.start)) m.start = -1; // older saves: the record's own start (fixed below)
                else m.start = std::clamp(m.start, 1, kMaxLevel);
                out.game.party[size_t(c)] = m;
                partyRead[size_t(c)] = true;
            }
        }
        else if (key == "scenario_genes") out.game.scenarioGenes = true;
        else if (key == "wornbag") out.game.wornInBag = true;
        else if (key == "flags") {
            std::string w;
            for (size_t i = 0; i < out.game.flags.size() && l >> w; ++i)
                out.game.flags[i] = uint32_t(std::strtoul(w.c_str(), nullptr, 16));
        } else if (key == "vars" || key == "items" || key == "otherbag") {
            std::string kv;
            while (l >> kv) {
                const size_t eq = kv.find('=');
                if (eq == std::string::npos) continue;
                // (checked: atoi's out-of-range is undefined; a bag's counts stay 0..99 - a damaged
                // huge one would overflow the +1s that add to it - the vars keep any 32-bit value)
                auto num = [](const char* p) {
                    return int(std::clamp<long long>(std::strtoll(p, nullptr, 10), INT32_MIN, INT32_MAX));
                };
                const int k = num(kv.c_str()), v = num(kv.c_str() + eq + 1);
                if (key == "vars") out.game.vars[k] = v;
                else if (key == "otherbag") out.game.otherBag[k] = std::clamp(v, 0, kMaxItemCount);
                else out.game.items[k] = std::clamp(v, 0, kMaxItemCount);
            }
        } else if (key == "noencounters") {
            for (size_t r = 0; r < out.game.noEncounters.size(); ++r) {
                int v = 0;
                if (l >> v) out.game.noEncounters[r] = v != 0;
            }
        } else if (key == "walkexp") {
            for (int& e : out.game.walkExp)
                if (l >> e) e = std::clamp(e, 0, 100000);
        } else if (key == "boxes") {
            int b;
            while (l >> b) out.game.openedBoxes.push_back(b);
            std::vector<int>& boxes = out.game.openedBoxes; // (each once: older saves may repeat them)
            std::sort(boxes.begin(), boxes.end());
            boxes.erase(std::unique(boxes.begin(), boxes.end()), boxes.end());
        } else if (key == "treasure") {
            int sc = -1, id, item;
            if (l >> sc && sc >= 0 && sc < kScenarios)
                while (l >> id >> item) out.game.treasure[size_t(sc)].push_back({id, item});
        }
    }
    // (every line ends in a newline, and a save of any version has these six and all the party, in
    // this file's order or the Vita import's: boxes and what follows it aren't in the import's)
    const bool wholeParty = std::all_of(partyRead.begin(), partyRead.end(), [](bool b) { return b; }); // (each record parsed, not just named)
    if (out.area < 0 || out.area >= kNumAreas || out.map < 0 || out.map >= kNumMaps || !lastLineWhole || parts < 6 || !wholeParty) return fail("incomplete save");
    ensureStartingGenes(out.game); // saves from before genes were kept
    { // saves from before the start level was kept: each record's own (0..2 are the scenario's block in play)
        const Party fresh = newParty();
        const int sc = std::clamp(out.game.scenario, 0, kScenarios - 1);
        for (int c = 0; c < kCharacters; ++c) {
            const PartyMember& own = fresh[size_t(c < 3 ? 4 + 3 * sc + c : c)];
            if (out.game.party[size_t(c)].start < 1) out.game.party[size_t(c)].start = own.start;
            for (int k = 0; k < 4; ++k) // (and its plates, the same way: not scenario 0's for a scenario 1 save)
                if (genesMissing[size_t(c)][size_t(k)]) out.game.party[size_t(c)].genes[k] = own.genes[k];
        }
    }
    out.leader = std::clamp(out.leader, 0, 3);
    out.game.oz = std::clamp(out.game.oz, 0, 9999999);
    if (!placeLines) out.setPlace(out.game.scenario, out.placeInPlay()); // (an older file, a resume point, an import)
    s = std::move(out);
    return true;
}

} // namespace cr
