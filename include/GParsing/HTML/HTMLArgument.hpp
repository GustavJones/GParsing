#pragma once
#include "GParsing/Core/Strings.hpp"
#include <cstddef>

namespace GParsing {
	template <typename CharT>
	class HTMLArgument
	{
	private:
		GParsing::String<CharT> m_key;
		GParsing::String<CharT> m_value;
	public:
    // void SetKey(const CharT* _name, const size_t _nameLen) noexcept {
    //   m_key.resize(_nameLen);
    //
    //   for (size_t index = 0; index < _nameLen; index++)
    //   {
    //     m_key[index] = _name[index];
    //   }
    // }

    void SetKey(const GParsing::String<CharT>& _name) noexcept { m_key = _name; }
    const GParsing::String<CharT> &GetKey() const noexcept { return m_key; }
    const size_t GetKeySize() const { return m_key.Length(); }

    // void SetValue(const CharT* _value, const size_t _valueLen) noexcept {
    //   m_value.resize(_valueLen);
    //
    //   for (size_t index = 0; index < _valueLen; index++)
    //   {
    //     m_value[index] = _value[index];
    //   }
    // }

    void SetValue(const GParsing::String<CharT>& _value) noexcept { m_value = _value; }
    const GParsing::String<CharT> &GetValue() const noexcept { return m_value; }
    const size_t GetValueSize() const { return m_value.Length(); }
	};

}
