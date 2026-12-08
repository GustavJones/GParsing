#pragma once
#include <cstddef>
#include "GParsing/Core/Strings.hpp"

namespace GParsing {
	enum class HTMLWhitespace {
		Space = ' ',
		Tab = '\t'
	};

	enum class HTMLNewline {
		LF = '\n',
		CR = '\r',
	};

	template<typename CharT>
	bool HTMLIsWhitespace(const size_t _index, const GParsing::String<CharT> &_buffer) noexcept {
		if (_index >= _buffer.Length())  return false;
		switch (_buffer[_index]) {
			case (CharT)HTMLWhitespace::Space:
			{
				return true;
				break;
			}
			case (CharT)HTMLWhitespace::Tab:
			{
				return true;
				break;
			}
			default:
			{
				return false;
				break;
			}
		}
	}

	template<typename CharT>
	GParsing::String<CharT> HTMLGetWhitespaceString() noexcept {
		GParsing::String<CharT> output;
		output.Append((CharT)HTMLWhitespace::Space);
		return output;
	}

	template<typename CharT>
	GParsing::String<CharT> HTMLGetAllWhitespacesString() noexcept {
		GParsing::String<CharT> output;
		output.Append((CharT)HTMLWhitespace::Space);
		output.Append((CharT)HTMLWhitespace::Tab);
		return output;
	}

	template<typename CharT>
	bool HTMLIsNewline(const size_t _index, const GParsing::String<CharT> &_buffer) noexcept {
		if (_index >= _buffer.Length())  return false;
		switch (_buffer[_index]) {
			case (CharT)HTMLNewline::LF:
			{
				return true;
				break;
			}
			case (CharT)HTMLNewline::CR:
			{
				return true;
				break;
			}
			default:
			{
				return false;
				break;
			}
		};
	}

	template<typename CharT>
	size_t HTMLGetNewlineSize(const size_t _index, const GParsing::String<CharT> &_buffer) noexcept {
		if (!HTMLIsNewline(_index, _buffer)) return 0;

		switch (_buffer[_index]) {
			case (CharT)HTMLNewline::LF:
			{
				return 1;
				break;
			}
			case (CharT)HTMLNewline::CR:
			{
				if (_index + 1 > _buffer.Length()) return 1;
				if (_buffer[_index + 1] == (CharT)HTMLNewline::LF) {
					return 2;
				}
				else {
					return 1;
				}
				break;
			}
		};

		return 0;
	}

	template<typename CharT>
	GParsing::String<CharT> HTMLGetNewlineString() noexcept {
		GParsing::String<CharT> output;
		output.Append((CharT)HTMLNewline::CR);
		output.Append((CharT)HTMLNewline::LF);
		return output;
	}

	template<typename CharT>
	GParsing::String<CharT> HTMLGetAllNewlinesString() noexcept {
		GParsing::String<CharT> output;
		output.Append((CharT)HTMLNewline::CR);
		output.Append((CharT)HTMLNewline::LF);
		return output;
	}
}
