#pragma once
#include "GParsing/JSON/JSONWhitespace.hpp"
#include "GParsing/JSON/JSONElement.hpp"
#include "GParsing/JSON/JSONValue.hpp"
#include <vector>
#include <utility>
#include <stdexcept>
#include <fstream>

namespace GParsing {
  template <typename CharT>
	class JSONObject : public JSONElement<CharT>
	{
	public:
		JSONObject() = default;
		JSONObject(const std::vector<JSONString<CharT>>& _keys, const std::vector<JSONValue<CharT>>& _values) {
			if (_keys.size() != _values.size())
			{
				throw std::runtime_error("Buffers not the same size");
			}

			m_members.reserve(_keys.size());
			for (size_t i = 0; i < _keys.size(); i++)
			{
				m_members.push_back({_keys[i], _values[i]});
			}
		}

		JSONObject* Copy() const override {
			return new JSONObject(*this);
		}

		bool Parse(const GParsing::String<CharT> &_buffer) override {
			size_t objectScopeCount = 0;
			size_t arrayScopeCount = 0;
      bool inStringScope = false;
			State state;
			m_members.clear();

			GParsing::String<CharT> buffer = _buffer;
			GParsing::String<CharT> tempBuffer;
			std::pair<JSONString<CharT>, JSONValue<CharT>> member;
			state = State::NORMAL;
			size_t index = 0;

			buffer.Trim({
				static_cast<CharT>(JSONWhitespace::SPACE),
				static_cast<CharT>(JSONWhitespace::LINEFEED),
				static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB),
				static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN),
			});

			if (buffer.Length() <= 0)
			{
				m_members.clear();
				return false;
			}
			else if (buffer[0] != '{' || buffer[buffer.Length() - 1] != '}')
			{
				m_members.clear();
				return false;
			}
			else
			{
				buffer.Erase(0, 1);
				buffer.Erase(buffer.Length() - 1, 1);
			}

			while (index < buffer.Length())
			{
        auto &c = buffer[index];
				switch (state)
				{
				case State::NORMAL:
				{
					switch (c)
					{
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
						state = State::KEY;
						tempBuffer.Append(c);
						break;
					}

					break;
				}
				case State::KEY:
				{
					switch (c)
					{
					case ':':
					{
						state = State::VALUE;

						if (!member.first.Parse(tempBuffer))
						{
							m_members.clear();
							return false;
						}
						tempBuffer.Resize(0);

						break;
					}
					default:
						tempBuffer.Append(c);
						break;
					}

					break;
				}
				case State::VALUE:
				{
					switch (c)
					{
					case ',':
					{
						if (objectScopeCount > 0 || arrayScopeCount > 0 || inStringScope)
						{
							tempBuffer.Append(c);
							break;
						}

						state = State::NORMAL;
						if (!member.second.Parse(tempBuffer))
						{
							m_members.clear();
							return false;
						}
						tempBuffer.Resize(0);

						m_members.push_back(member);

						member = std::pair<JSONString<CharT>, JSONValue<CharT>>();

						break;
					}
          case '\"':
          {
            if (inStringScope) {
              inStringScope = false;
              tempBuffer.Append(c);

              if (index == buffer.Length() - 1)
              {
                if (objectScopeCount > 0 || arrayScopeCount > 0)
                {
                  m_members.clear();
                  return false;
                  break;
                }

                if (!member.second.Parse(tempBuffer))
                {
                  m_members.clear();
                  return false;
                }
                tempBuffer.Resize(0);

                m_members.push_back(member);
              }
            } else {
              inStringScope = true;
              tempBuffer.Append(c);

              if (index == buffer.Length() - 1)
              {
                if (objectScopeCount > 0 || arrayScopeCount > 0)
                {
                  m_members.clear();
                  return false;
                  break;
                }

                if (!member.second.Parse(tempBuffer))
                {
                  m_members.clear();
                  return false;
                }
                tempBuffer.Resize(0);

                m_members.push_back(member);
              }
            }
            break;
          }
					case '{':
					{
						objectScopeCount++;
						tempBuffer.Append(c);
						break;
					}
					case '[':
					{
						arrayScopeCount++;
						tempBuffer.Append(c);
						break;
					}
					case '}':
					{
						if (objectScopeCount > 0)
						{
							objectScopeCount--;
							tempBuffer.Append(c);
						}
						else
						{
							m_members.clear();
							return false;
						}

						break;
					}
					case ']':
					{
						if (arrayScopeCount > 0)
						{
							arrayScopeCount--;
							tempBuffer.Append(c);
						}
						else
						{
							m_members.clear();
							return false;
						}

						break;
					}
					default:
						tempBuffer.Append(c);

						if (index == buffer.Length() - 1)
						{
							if (objectScopeCount > 0 || arrayScopeCount > 0)
							{
								m_members.clear();
								return false;
								break;
							}

							if (!member.second.Parse(tempBuffer))
							{
								m_members.clear();
								return false;
							}
							tempBuffer.Resize(0);

							m_members.push_back(member);
						}
						break;
					}

					break;
				}
				}

				index++;
			}

			return true;
		}

		bool Parse(const std::string &_filePath) {
			std::fstream f;
			std::vector<CharT> buffer;

			f.open(_filePath, std::fstream::in | std::fstream::ate);
			if (f.is_open())
			{
				buffer.resize(f.tellg());
				f.seekg(f.beg);
				f.read(reinterpret_cast<char *>(buffer.data()), buffer.size());
				f.close();
				return Parse(buffer);
			}
			else
			{
				f.close();
				return false;
			}
		}

		bool Serialize(GParsing::String<CharT>& _buffer) override {
			GParsing::String<CharT> tempBuffer;

			_buffer.Resize(0);
			_buffer.Append('{');

			for (size_t i = 0; i < m_members.size(); i++)
			{
				_buffer.Append(' ');
				if (!m_members[i].first.Serialize(tempBuffer))
				{
					_buffer.Resize(0);
					return false;
				}

				_buffer.Append(tempBuffer);
				_buffer.Append(':');
				_buffer.Append(' ');

				if (!m_members[i].second.Serialize(tempBuffer))
				{
					_buffer.Resize(0);
					return false;
				}

				_buffer.Append(tempBuffer);

				if (i < m_members.size() - 1)
				{
					_buffer.Append(',');
				}
			}

			_buffer.Append(' ');
			_buffer.Append('}');

			return true;
		}

		bool Serialize(const std::string& _filePath) {
			std::fstream f;
			std::vector<CharT> buffer;

			if (!Serialize(buffer))
			{
				return false;
			}

			f.open(_filePath, std::fstream::out);
			if (f.is_open())
			{
				f.write(reinterpret_cast<char *>(buffer.data()), buffer.size());
				f.close();
				return true;
			}
			else
			{
				f.close();
				return false;
			}
		}

		void AddMember(const JSONString<CharT>& _key, const JSONValue<CharT>& _value) {
			m_members.push_back({ _key, _value });
		}

		void RemoveMember(const size_t _index) {
			m_members.erase(m_members.begin() + _index);
		}

		const size_t GetMembersCount() const {
			return m_members.size();
		}

		void GetMember(JSONString<CharT>& _key, JSONValue<CharT>& _value, const size_t _index) const {
			_key = m_members[_index].first;
			_value = m_members[_index].second;
		}

		void SetMember(const JSONString<CharT>& _key, const JSONValue<CharT>& _value, const size_t _index) {
			m_members[_index].first = _key;
			m_members[_index].second = _value;
		}

		JSONValue<CharT>& operator[](const JSONString<CharT> &_key) {
			for (auto& member : m_members)
			{
				if (member.first == _key)
				{
					return member.second;
				}
			}

			throw std::runtime_error("Key not in object");
		}

		const JSONValue<CharT>& operator[](const JSONString<CharT> &_key) const {
			for (auto& member : m_members)
			{
				if (member.first == _key)
				{
					return member.second;
				}
			}

			throw std::runtime_error("Key not in object");
		}

	private:
		enum class State
		{
			NORMAL,
			KEY,
			VALUE,
		};

		std::vector<std::pair<JSONString<CharT>, JSONValue<CharT>>> m_members;
	};
}
