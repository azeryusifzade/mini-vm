/*
 * Mini-VM (mvm)
 * Copyright (C) 2026 Azer Yusifzade & Vugar Ahadli
 * Contact: azeryusifzade29@gmail.com | vuqar@div.edu.az
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/*
 * Mini-VM (mvm)
 * Copyright (C) 2026 Azer Yusifzade
 * Contact: azeryusifzade29@gmail.com
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <binary_reader.hpp>

BinaryReader::BinaryReader(const std::string& filename) : stream(filename, std::ios::binary)
{
    if (!stream)
    {
        throw std::runtime_error("Could not program file: " + filename);   
    }
}


/**
 * Reads 1 byte from the file.
 **/
std::optional<U1> BinaryReader::readU1()
{
    U1 buffer[1];
    if (!stream.read(reinterpret_cast<char*>(buffer), sizeof(U1)))
    {
        return -1;
    }  
    return buffer[0];
}


/**
 * Reads 2 bytes from the file.
 **/
std::optional<U2> BinaryReader::readU2()
{
    U1 buffer[2];
    if (!stream.read(reinterpret_cast<char*>(buffer), sizeof(U2)))
    {
        return -1;
    }
    return (U2(buffer[0]) << 8) | U2(buffer[1]);
}


/**
 * Reads 4 bytes from the file.
 **/
std::optional<U4> BinaryReader::readU4()
{
    U1 buffer[4];
    if (!stream.read(reinterpret_cast<char*>(buffer), sizeof(U4)))
    {
        return -1;
    }
    return (U4(buffer[0]) << 24) | (U4(buffer[1]) << 16) | (U4(buffer[2]) << 8) | U4(buffer[3]);
}

/**
 * Reads 8 bytes from the file.
 **/
std::optional<U8> BinaryReader::readU8()
{
    U1 buffer[8];
    if (!stream.read(reinterpret_cast<char*>(buffer), sizeof(U8)))
    {
        return -1;
    }
    U8 val = 0;

    for(int i = 0; i < 8; ++i)
    {
        val |= U8(buffer[i]) << (i * 8);
    }
    return val;
}

/**
 * Reads (N) bytes from the file.
 **/
std::vector<U1> BinaryReader::readBytes(std::size_t count)
{
    std::vector<U1> buffer(count);
    if (count > 0 && !stream.read(reinterpret_cast<char*>(buffer.data()), count))
        throw std::runtime_error("Unexpected end of file.");
    return buffer;
}

/**
 * Skips (N) bytes in the file.
 **/
void BinaryReader::skip(std::size_t bytes)
{
    stream.seekg(bytes, std::ios::cur);
}
