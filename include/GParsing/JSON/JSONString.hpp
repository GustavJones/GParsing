#pragma once
#include "GParsing/JSON/JSONWhitespace.hpp"
#include "GParsing/JSON/JSONElement.hpp"
#include <string>
#include <vector>

namespace GParsing {
	template <typename CharT>
	class JSONString : public JSONElement<CharT>
	{
	private:
		enum class State{
			NORMAL,
			TEXT,
			ESCAPE,
			UNICODE
		};

		GParsing::String<CharT> m_string;

	public:
		JSONString() = default;
		JSONString(const GParsing::String<CharT> &_string) : m_string(_string) {} 

		// JSONString(const std::vector<CharT>& _string) : m_string(_string) {}
		// JSONString(const std::string &_string) : m_string(_string.begin(), _string.end()) {}
		// JSONString(const char *_string) {
		//     const std::string str = _string;
		//     m_string = std::vector<CharT>(str.begin(), str.end());
		//   }

		const GParsing::String<CharT> &GetString() const { return m_string; }
		GParsing::String<CharT> &GetString() { return m_string; }
		void SetString(const GParsing::String<CharT>&_string) { m_string = _string; }

		bool Parse(const GParsing::String<CharT> &_buffer) override {
			State state = State::NORMAL;

			size_t index = 0;

			while (index < _buffer.Length())
			{
				switch (state)
				{
				case State::NORMAL:
				{
					switch (_buffer[index])
					{
					case '\"':
					{
						state = State::TEXT;
						break;
					}
					case static_cast<CharT>(JSONWhitespace::SPACE):
					{
						break;
					}
					case static_cast<CharT>(JSONWhitespace::LINEFEED):
					{
						break;
					}
					case static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB):
					{
						break;
					}
					case static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN):
					{
						break;
					}
					default:
						return false;
						break;
					}

					break;
				}
				case State::TEXT:
				{
					switch (_buffer[index])
					{
					case '\\':
					{
						state = State::ESCAPE;
						break;
					}
					case '\"':
					{
						index = _buffer.Length();
						break;
					}
					default:
						m_string.Append(_buffer[index]);
						break;
					}

					break;
				}
				case State::ESCAPE:
				{
					switch (_buffer[index])
					{
					case '\\':
					{
						state = State::TEXT;
						m_string.Append('\\');
						break;
					}
					case '\"':
					{
						state = State::TEXT;
						m_string.Append('\"');
						break;
					}
					case '/':
					{
						state = State::TEXT;
						m_string.Append('/');
						break;
					}
					case 'b':
					{
						state = State::TEXT;
						m_string.Append('\b');
						break;
					}
					case 'f':
					{
						state = State::TEXT;
						m_string.Append('\f');
						break;
					}
					case 'n':
					{
						state = State::TEXT;
						m_string.Append('\n');
						break;
					}
					case 'r':
					{
						state = State::TEXT;
						m_string.Append('\r');
						break;
					}
					case 't':
					{
						state = State::TEXT;
						m_string.Append('\t');
						break;
					}
					case 'u':
					{
						state = State::UNICODE;
						break;
					}
					default:
						m_string.Resize(0);
						return false;
						break;
					}

					break;
				}
				case State::UNICODE:
				{
					std::string hex;

					if (index > _buffer.Length() - 4)
					{
						m_string.Resize(0);
						return false;
					}

					for (size_t i = 0; i < 4; i++)
					{
						hex += _buffer[index + i];
					}

					try
					{
						m_string.Append(std::stoull(hex, nullptr, 16));
					}
					catch (const std::exception&)
					{
						m_string.Resize(0);
						return false;
					}

					state = State::NORMAL;
					index += 3;

					break;
				}
				}

				index++;
			}

			return true;
		}

		bool Serialize(GParsing::String<CharT>& _buffer) override {
			_buffer = m_string;

			for (int64_t index = _buffer.Length() - 1; index >= 0; index--)
			{
				switch (_buffer[index])
				{
				case '\"':
					_buffer.Insert(index, '\\');
					break;
				case '\\':
					_buffer.Insert(index, '\\');
					break;
				case '/':
					_buffer.Insert(index, '\\');
					break;
				case '\b':
					_buffer[index] = 'b';
					_buffer.Insert(index, '\\');
					break;
				case '\f':
					_buffer[index] = 'f';
					_buffer.Insert(index, '\\');
					break;
				case '\n':
					_buffer[index] = 'n';
					_buffer.Insert(index, '\\');
					break;
				case '\r':
					_buffer[index] = 'r';
					_buffer.Insert(index, '\\');
					break;
				case '\t':
					_buffer[index] = 't';
					_buffer.Insert(index, '\\');
					break;
				default:
					break;
				}
			}

			_buffer.Insert(0, '\"');
			_buffer.Append('\"');
			return true;
		}

		void Append(const std::vector<CharT> &_append) {
			m_string.Append(_append);
		}

		void Append(const CharT _append) {
			m_string.Append(_append);
		}

		JSONString* Copy() const override {
			return new JSONString(*this);
		}

		bool operator==(const JSONString<CharT> &_str) const {
			if (_str.m_string.size() != m_string.size())
			{
				return false;
			}

			for (size_t i = 0; i < m_string.size(); i++)
			{
				if (_str.m_string[i] != m_string[i])
				{
					return false;
				}
			}

			return true;
		}
	};
}
