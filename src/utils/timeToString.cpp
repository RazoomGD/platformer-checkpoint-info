#include "utils.hpp"

std::string timeToString(double time) {
	if (time < 10) return fmt::format("{:.2f}s", time);
	if (time < 60) return fmt::format("{:.1f}s", time);
	return fmt::format("{}m {}s", int(std::ceil(time)) / 60, int(std::ceil(time)) % 60);
}
