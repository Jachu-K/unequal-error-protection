#include "frame.hpp"

#include <stdexcept>

std::vector<bool> buildFrame(const std::vector<bool>& a, const std::vector<bool>& b) {
    auto result = a;
    result.insert( result.end(), b.begin(), b.end() );
    return result;
}

std::pair<std::vector<bool>, std::vector<bool>>
splitFrame(const std::vector<bool>& frame, Strategy s) {
    if((int)(frame.size()) != cost(s)){
		throw std::invalid_argument("splitframe : dlugosc ramki nie pasuje do strategii");
	}
	
	auto cut = frame.begin() + length(s.a);
	std::pair<std::vector<bool>,std::vector<bool>> res = {std::vector<bool>(frame.begin(), cut), std::vector<bool>(cut, frame.end())};
	return res;
}
