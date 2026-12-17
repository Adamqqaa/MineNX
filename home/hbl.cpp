// Adapted 2026-12-18 from PersonaNX v2.0 AppletLauncher.cpp, GPL-3.0.
// Only prepare the standard Atmosphere hbloader on demand. Leave hbmenu.nro alone.
#include <switch.h>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <cstring>
#include <vector>
namespace {
constexpr const char* kHblAppletDir = "sdmc:/switch/CardsNX/bin/hbl-applet";
constexpr const char* kHblDir = "sdmc:/switch/CardsNX/bin/hbl";
constexpr const char* kHblNsp = "sdmc:/atmosphere/hbl.nsp";
}

// ECS supplies raw code, so match both the process type and the physical
// memory pool to the game or Album that will host hbloader.
static bool configureHblHost(std::vector<char>& npdm, bool applet) {
    auto read = [&](size_t off) {
        u32 value;
        std::memcpy(&value, npdm.data() + off, sizeof(value));
        return value;
    };
    if (npdm.size() < 0x80 || read(0) != 0x4154454D) return false;
    const size_t aci = read(0x70), acid = read(0x78);
    if (aci + 0x38 > npdm.size() || acid + 0x238 > npdm.size() ||
        read(aci) != 0x30494341 || read(acid + 0x200) != 0x44494341) return false;
    auto setType = [&](size_t base, size_t descriptor) {
        size_t start = base + read(descriptor), bytes = read(descriptor + 4);
        if (start > npdm.size() || bytes > npdm.size() - start || bytes % 4) return false;
        for (size_t off = start; off < start + bytes; off += 4) {
            if ((read(off) & 0x3FFF) != 0x1FFF) continue;
            const u32 cap = ((applet ? 2u : 1u) << 14) | 0x1FFF;
            std::memcpy(npdm.data() + off, &cap, sizeof(cap));
            return true;
        }
        return false;
    };
    if (!setType(aci, aci + 0x30) || !setType(acid, acid + 0x230)) return false;
    const u32 flags = (read(acid + 0x20C) & ~0x3Cu) | (applet ? 4u : 0u);
    std::memcpy(npdm.data() + acid + 0x20C, &flags, sizeof(flags));
    return true;
}

static bool prepareHbl() {
    std::error_code ec;
    const std::string mainPath = std::string(kHblDir) + "/main";
    const std::string npdmPath = std::string(kHblDir) + "/main.npdm";
    const std::string stampPath = std::string(kHblDir) + "/source-size";
    if (!std::filesystem::exists(kHblNsp, ec)) return false;
    // "-app": stamp of npdms patched to application type (older ones get redone).
    const std::string size = std::to_string(std::filesystem::file_size(kHblNsp, ec)) + "-app-pool-v2-and-applet";
    {
        std::ifstream stamp(stampPath);
        std::string seen;
        if (std::getline(stamp, seen) && seen == size
            && std::filesystem::exists(mainPath, ec) && std::filesystem::exists(npdmPath, ec)
            && std::filesystem::exists(std::string(kHblAppletDir) + "/main", ec)
            && std::filesystem::exists(std::string(kHblAppletDir) + "/main.npdm", ec))
            return true;
    }
    // PFS0: header, file entries {u64 offset, u64 size, u32 name, u32 pad},
    // string table, then the file data.
    std::ifstream in(kHblNsp, std::ios::binary);
    std::vector<char> nsp{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    struct Header { u32 magic, count, strings, reserved; };
    struct Entry { u64 offset, size; u32 name, reserved; };
    if (nsp.size() < sizeof(Header)) return false;
    Header h;
    std::memcpy(&h, nsp.data(), sizeof(h));
    const std::size_t entriesEnd = sizeof(Header) + std::size_t(h.count) * sizeof(Entry);
    if (h.magic != 0x30534650 /* PFS0 */ || h.count > 16 || entriesEnd + h.strings > nsp.size()) return false;
    const std::size_t dataStart = entriesEnd + h.strings;
    std::filesystem::create_directories(kHblDir, ec);
    std::filesystem::create_directories(kHblAppletDir, ec);
    bool gotMain = false, gotNpdm = false;
    for (u32 i = 0; i < h.count; ++i) {
        Entry e;
        std::memcpy(&e, nsp.data() + sizeof(Header) + i * sizeof(Entry), sizeof(e));
        if (e.name >= h.strings || dataStart + e.offset + e.size > nsp.size()) return false;
        const char* name = nsp.data() + entriesEnd + e.name;
        const char* stringsEnd = nsp.data() + entriesEnd + h.strings;
        const std::string n(name, std::find(name, stringsEnd, '\0'));
        if (n != "main" && n != "main.npdm") continue;
        std::vector<char> data(nsp.begin() + dataStart + e.offset,
                               nsp.begin() + dataStart + e.offset + e.size);
        if (n == "main.npdm" && !configureHblHost(data, true)) return false;
        std::ofstream appletFile(std::string(kHblAppletDir) + "/" + n, std::ios::binary | std::ios::trunc);
        appletFile.write(data.data(), static_cast<std::streamsize>(data.size()));
        appletFile.close();
        if (!appletFile) return false;
        if (n == "main.npdm" && !configureHblHost(data, false)) return false;
        std::ofstream appFile(std::string(kHblDir) + "/" + n, std::ios::binary | std::ios::trunc);
        appFile.write(data.data(), static_cast<std::streamsize>(data.size()));
        appFile.close();
        if (!appFile) return false;
        (n == "main" ? gotMain : gotNpdm) = true;
    }
    if (gotMain && gotNpdm) std::ofstream(stampPath) << size;

    return gotMain && gotNpdm;
}
extern "C" bool prepareHomebrew(void){
 try {
  std::error_code ec;
  if(!std::filesystem::is_regular_file("sdmc:/hbmenu.nro",ec))return false;
  return prepareHbl();
 } catch(...) {return false;}
}
