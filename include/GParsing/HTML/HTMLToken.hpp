#pragma once
#include "GParsing/Core/Strings.hpp"
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace GParsing {

enum class HTMLTokenFlag {
  StartTagAutoClosing,
};

enum class HTMLTokenType {
  Unknown,
  Doctype,
  StartTag,
  EndTag,
  Text,
  Comment,
  Attribute,
  AttributeValue
};

template <typename CharT> 
class HTMLToken {
private:
  std::vector<HTMLTokenFlag> m_flags;
  HTMLTokenType m_type = HTMLTokenType::Unknown;
	GParsing::String<CharT> m_value;

public:
  HTMLToken() = default;

  bool AddFlag(const HTMLTokenFlag _flag) {
    for (const auto flag : m_flags)
    {
      if (_flag == flag)
      {
        return false;
      }
    }

    m_flags.push_back(_flag);
    return true;
  }

  bool RemoveFlag(const HTMLTokenFlag& _flag) {
    bool found = false;
    size_t removeIndex = 0;

    for (size_t index = 0; index < m_flags.size(); index++)
    {
      if (_flag == m_flags[index])
      {
        removeIndex = index;
        found = true;
      }
    }

    if (found)
    {
      m_flags.erase(m_flags.begin() + removeIndex, m_flags.begin() + removeIndex + 1);
      return true;
    }
    else
    {
      return false;
    }
  }

  const std::vector<HTMLTokenFlag>& GetFlags() const { return m_flags; }

  HTMLTokenType &Type() { return m_type; }
  const HTMLTokenType &Type() const { return m_type; }

	GParsing::String<CharT> &Value() { return m_value; }
  const GParsing::String<CharT> &Value() const { return m_value; }
};
} // namespace GParsing
