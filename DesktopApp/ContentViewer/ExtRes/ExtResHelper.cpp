#include "ExtResHelper.h"
#include <cstring>

namespace ExtResHelper_Imp
{
	const char* SpaceCharsStr = " \t\n\r\f\v";
	const size_t SpaceCharsLen = std::strlen(SpaceCharsStr);
}
using namespace ExtResHelper_Imp;

std::string ExtResHelper::SanitizeUrl(const char* url)
{
	if (!url) return std::string();

	std::string str;
	str.reserve(std::strlen(url));
	size_t src_pos = 0;
	bool is_start_check = true, is_prev_dot = false;
	unsigned char chr;
	while (chr = url[src_pos++]) {
		if (is_start_check) { // Skip non-ASCII-alpha characters
			if ((chr >= 'A' && chr <= 'Z') || (chr >= 'a' && chr <= 'z'))
				is_start_check = false;
			else continue;
		} else { // Skip whitespaces and collapse consecutive dots (".." or ". .") into a single "."
			if (std::memchr(SpaceCharsStr, chr, SpaceCharsLen))
				continue;
			if ('.' == chr) {
				if (is_prev_dot) continue;
				is_prev_dot = true;
			} else is_prev_dot = false;
		}
		str.push_back(chr);
	}

	return str;
}
