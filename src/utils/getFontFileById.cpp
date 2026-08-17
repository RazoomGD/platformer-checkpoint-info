#include "utils.hpp"

std::string getFontFileById(int id) {
    id--;
    if (id == -1) return "goldFont.fnt";
    else if (id == 0) return "bigFont.fnt";
    else if (id < 10) return fmt::format("gjFont0{}.fnt", id);
    else if (id < 60) return fmt::format("gjFont{}.fnt", id);
    return "bigFont.fnt";
}
