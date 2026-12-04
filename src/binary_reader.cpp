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
