#pragma once
#include "GParsing/Core/Strings.hpp"

namespace GParsing {
	enum class HTTPWhitespace {
		Space = ' ',
		Tab = '\t'
	};

	enum class HTTPNewline {
		LF = '\n',
		CR = '\r',
	};

	template<typename CharT>
	bool HTTPIsWhitespace(const size_t _index, const GParsing::String<CharT> &_buffer) noexcept {
		if (_index >= _buffer.Length())  return false;
		switch (_buffer[_index]) {
			case (CharT)HTTPWhitespace::Space:
			{
				return true;
				break;
			}
			case (CharT)HTTPWhitespace::Tab:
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
	GParsing::String<CharT> HTTPGetWhitespaceString() noexcept {
		GParsing::String<CharT> output;
		output.Append((CharT)HTTPWhitespace::Space);
		return output;
	}

	template<typename CharT>
	GParsing::String<CharT> HTTPGetAllWhitespacesString() noexcept {
		GParsing::String<CharT> output;
		output.Append((CharT)HTTPWhitespace::Space);
		output.Append((CharT)HTTPWhitespace::Tab);
		return output;
	}

	template<typename CharT>
	bool HTTPIsNewline(const size_t _index, const GParsing::String<CharT> &_buffer) noexcept {
		if (_index >= _buffer.Length())  return false;
		switch (_buffer[_index]) {
			case (CharT)HTTPNewline::LF:
			{
				return true;
				break;
			}
			case (CharT)HTTPNewline::CR:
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
	size_t HTTPGetNewlineSize(const size_t _index, const GParsing::String<CharT> &_buffer) noexcept {
		if (!HTTPIsNewline(_index, _buffer)) return 0;

		switch (_buffer[_index]) {
			case (CharT)HTTPNewline::LF:
			{
				return 1;
				break;
			}
			case (CharT)HTTPNewline::CR:
			{
				if (_index + 1 > _buffer.Length()) return 1;
				if (_buffer[_index + 1] == (CharT)HTTPNewline::LF) {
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
	GParsing::String<CharT> HTTPGetNewlineString() noexcept {
		GParsing::String<CharT> output;
		output.Append((CharT)HTTPNewline::CR);
		output.Append((CharT)HTTPNewline::LF);
		return output;
	}

	template<typename CharT>
	GParsing::String<CharT> HTTPGetAllNewlinesString() noexcept {
		GParsing::String<CharT> output;
		output.Append((CharT)HTTPNewline::CR);
		output.Append((CharT)HTTPNewline::LF);
		return output;
	}
}
