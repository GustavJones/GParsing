#pragma once
#include "GParsing/Core/Strings.hpp"
#include <cstdint>
#include <vector>
#include <cstddef>
#include <stdexcept>

namespace GParsing {
  enum class Endianness : uint8_t
  {
    BIG,
    LITTLE
  };

  template <typename CharT, typename BytesT>
  BytesT BytesFromBuffer(const GParsing::String<CharT>& _buffer, const size_t _index, const Endianness _endianness = Endianness::BIG) {
    const size_t bytesTSize = sizeof(BytesT) * 8;
    const size_t charTSize = sizeof(CharT) * 8;
    BytesT output = 0;
    size_t readAmount = 0;

    if (bytesTSize > charTSize)
    {
      if (bytesTSize % charTSize != 0)
      {
        throw std::runtime_error("Incompatable sizes");
      }

      readAmount = bytesTSize / charTSize;
    }
    else
    {
      readAmount = 1;
    }

    if (readAmount > _buffer.Length())
    {
      throw std::runtime_error("Not enough memory in buffer");
    }

    if (_endianness == Endianness::BIG)
    {
      for (size_t i = 0; i < readAmount; i++)
      {
        BytesT unshifted = static_cast<BytesT>(_buffer[_index + i]);
        size_t shiftAmount = ((i + 1) * charTSize <= bytesTSize) ? bytesTSize - ((i + 1) * charTSize) : 0;

        output |= unshifted << shiftAmount;
      }
    }
    else if (_endianness == Endianness::LITTLE)
    {
      for (size_t i = 0; i < readAmount; i++)
      {
        BytesT unshifted = static_cast<BytesT>(_buffer[_index + i]);
        size_t shiftAmount = i * charTSize;
        output |= unshifted << shiftAmount;
      }
    }
    else
    {
      throw std::runtime_error("Unknown endianness");
    }

    return output;
  }

  template <typename CharT, typename BytesT>
  GParsing::String<CharT> BufferFromBytes(const BytesT& _bytes, const Endianness _endianness = Endianness::BIG) {
    const size_t bytesTSize = sizeof(BytesT) * 8;
    const size_t charTSize = sizeof(CharT) * 8;
    std::vector<CharT> output;
    size_t writeAmount = 0;

    if (bytesTSize > charTSize)
    {
      if (bytesTSize % charTSize != 0)
      {
        throw std::runtime_error("Incompatable sizes");
      }

      writeAmount = bytesTSize / charTSize;
    }
    else
    {
      writeAmount = 1;
    }

    output.resize(writeAmount);

    if (_endianness == Endianness::BIG)
    {
      for (size_t i = 0; i < writeAmount; i++)
      {
        size_t shiftAmount = ((i + 1) * charTSize <= bytesTSize) ? bytesTSize - ((i + 1) * charTSize) : 0;
        output[i] = _bytes >> shiftAmount;
      }
    }
    else if (_endianness == Endianness::LITTLE)
    {
      for (size_t i = 0; i < writeAmount; i++)
      {
        size_t shiftAmount = i * charTSize;
        output[i] = _bytes >> shiftAmount;
      }
    }
    else
    {
      throw std::runtime_error("Unknown endianness");
    }

    return output;
  }
}
