#include "config.h"
#include "SimpleIni.h"

TapeDelays load_config(const std::string& path) {
    TapeDelays delays;
    CSimpleIniA ini;
    ini.SetUnicode();

    SI_Error rc = ini.LoadFile(path.c_str());
    if (rc < 0) {
        return delays;
    }

    delays.read_delay = std::chrono::milliseconds(
        ini.GetLongValue("Delays", "read_delay_ms", 0));
    delays.write_delay = std::chrono::milliseconds(
        ini.GetLongValue("Delays", "write_delay_ms", 0));
    delays.rewind_delay = std::chrono::milliseconds(
        ini.GetLongValue("Delays", "rewind_delay_ms", 0));
    delays.shift_delay = std::chrono::milliseconds(
        ini.GetLongValue("Delays", "shift_delay_ms", 0));
    return delays;
}


std::string load_tmp_tape_config(const std::string& path) {
    std::string tmp_tape_folder;
    CSimpleIniA ini;
    ini.SetUnicode();

    SI_Error rc = ini.LoadFile(path.c_str());
    if (rc < 0) {
        return "";
    }

    tmp_tape_folder = ini.GetValue("TmpTapes", "tmp_tape_folder", "");

    return tmp_tape_folder;
}
