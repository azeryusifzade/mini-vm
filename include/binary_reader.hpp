#pragma once

#include <fstream>
#include <string>
#include <vector>
#include <optional>
#include "types.hpp"

class BinaryReader
{
public:
    explicit BinaryReader(const std::string& filename);

    std::optional<U1> readU1();
    std::optional<U2> readU2();
    std::optional<U4> readU4();
    std::optional<U8> readU8();

    std::vector<U1> readBytes(std::size_t count);
    void skip(std::size_t bytes);

private:
    std::ifstream stream;
};