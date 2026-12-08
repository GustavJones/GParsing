#pragma once
#include "GParsing/JSON/JSONWhitespace.hpp"
#include "GParsing/JSON/JSONValue.hpp"
#include <vector>

namespace GParsing {
  template <typename CharT>
	class JSONArray : public JSONElement<CharT>
	{
	public:
		JSONArray() = default;

		JSONArray(const std::vector<JSONValue<CharT>> &_array) : m_values(_array) {}

		JSONArray* Copy() const override {
			return new JSONArray(*this);
		}

		bool Parse(const GParsing::String<CharT> &_buffer) override {
			State state;
			size_t objectScopeCount = 0;
			size_t arrayScopeCount = 0;
			size_t index = 0;
			GParsing::String<CharT> buffer = _buffer;
			GParsing::String<CharT> valueBuffer;
			state = State::NORMAL;

			buffer.Trim({
					static_cast<CharT>(JSONWhitespace::SPACE),
					static_cast<CharT>(JSONWhitespace::LINEFEED),
					static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB),
					static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN),
			});

			if (buffer.Length() <= 0)
			{
				m_values.clear();
				return false;
			}
			else if (buffer[0] != '[' || buffer[buffer.Length() - 1] != ']')
			{
				m_values.clear();
				return false;
			}
			else
			{
				buffer.Erase(0, 1);
				buffer.Erase(buffer.Length() - 1, 1);
			}

			if (buffer.Length() == 0)
			{
				return true;
			}

			while (index < buffer.Length())
			{
				switch (state)
				{
				case State::NORMAL:
				{
					switch (static_cast<JSONWhitespace>(buffer[index]))
					{
					case JSONWhitespace::SPACE:
					{
						break;
					}
					case JSONWhitespace::LINEFEED:
					{
						break;
					}
					case JSONWhitespace::HORIZONTAL_TAB:
					{
						break;
					}
					case JSONWhitespace::CARRIAGE_RETURN:
					{
						break;
					}
					default:
						state = State::VALUE;

						if (buffer[index] == '[')
						{
							arrayScopeCount++;
						}
						else if (buffer[index] == '{')
						{
							objectScopeCount++;
						}
						
						valueBuffer.Append(buffer[index]);
						break;
					}

					break;
				}
				case State::VALUE:
				{
					switch (buffer[index])
					{
					case ',':
					{
            if (arrayScopeCount > 0 || objectScopeCount > 0) {
              valueBuffer.Append(buffer[index]);

              if (index == buffer.Length() - 1)
              {
								valueBuffer.Trim({
                  static_cast<CharT>(JSONWhitespace::SPACE),
                  static_cast<CharT>(JSONWhitespace::LINEFEED),
                  static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB),
                  static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN),
								});

                m_values.emplace_back();
                if (!m_values[m_values.size() - 1].Parse(valueBuffer))
                {
                  m_values.clear();
                  return false;
                }

                return true;
              }

              break;
            }

						state = State::NORMAL;

						valueBuffer.Trim({
							static_cast<CharT>(JSONWhitespace::SPACE),
							static_cast<CharT>(JSONWhitespace::LINEFEED),
							static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB),
							static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN),
						});

						m_values.emplace_back();
						if (!m_values[m_values.size() - 1].Parse(valueBuffer)) {
							m_values.clear();
							return false;
						}

						valueBuffer.Resize(0);
						break;
					}
					case '[':
					{
						arrayScopeCount++;
						valueBuffer.Append(buffer[index]);
						break;
					}
					case '{':
					{
						objectScopeCount++;
						valueBuffer.Append(buffer[index]);
						break;
					}
					case ']':
					{
						if (arrayScopeCount > 0)
						{
							arrayScopeCount--;
							valueBuffer.Append(buffer[index]);
						}
						else
						{
							valueBuffer.Trim({
								static_cast<CharT>(JSONWhitespace::SPACE),
								static_cast<CharT>(JSONWhitespace::LINEFEED),
								static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB),
								static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN),
							});

							m_values.emplace_back();
							if (!m_values[m_values.size() - 1].Parse(valueBuffer))
							{
								m_values.clear();
								return false;
							}

							return true;
						}

						break;
					}
					case '}':
					{
						if (objectScopeCount > 0)
						{
							objectScopeCount--;
							valueBuffer.Append(buffer[index]);
						}
						else
						{
							m_values.clear();
							return false;
						}

						break;
					}
					default:
						valueBuffer.Append(buffer[index]);

						if (index == buffer.Length() - 1)
						{
							valueBuffer.Trim({
								static_cast<CharT>(JSONWhitespace::SPACE),
								static_cast<CharT>(JSONWhitespace::LINEFEED),
								static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB),
								static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN),
							});

							m_values.emplace_back();
							if (!m_values[m_values.size() - 1].Parse(valueBuffer))
							{
								m_values.clear();
								return false;
							}

							return true;
						}
						break;
					}

					break;
				}
				}

				index++;
			}

			valueBuffer.Trim({
				static_cast<CharT>(JSONWhitespace::SPACE),
				static_cast<CharT>(JSONWhitespace::LINEFEED),
				static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB),
				static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN),
			});

			m_values.emplace_back();
			if (!m_values[m_values.size() - 1].Parse(valueBuffer))
			{
				m_values.clear();
				return false;
			}

			return true;
		}

		bool Serialize(GParsing::String<CharT>& _buffer) override {
			GParsing::String<CharT> tempBuffer;

			_buffer.Resize(0);
			_buffer.Append('[');

			for (size_t i = 0; i < m_values.size(); i++)
			{
				if (!m_values[i].Serialize(tempBuffer))
				{
					_buffer.Resize(0);
					return false;
				}

				_buffer.Append(tempBuffer);
				
				if (i < m_values.size() - 1)
				{
					_buffer.Append(',');
					_buffer.Append(static_cast<CharT>(JSONWhitespace::SPACE));
				}
			}

			_buffer.Append(']');

			return true;
		}

		const JSONValue<CharT>& operator[](const size_t _index) const {
			return GetValue(_index);
		}

		JSONValue<CharT>& operator[](const size_t _index) {
			return GetValue(_index);
		}

		const size_t GetSize() const {
			return m_values.size();
		}

		const JSONValue<CharT>& GetValue(const size_t _index) const {
			return m_values[_index];
		}

		JSONValue<CharT>& GetValue(const size_t _index) {
			return m_values[_index];
		}

		void PushValue(const JSONValue<CharT>& _value) {
			m_values.push_back(_value);
		}

		void PopValue()
		{
			m_values.pop_back();
		}

		void RemoveValue(const size_t _index) {
			m_values.erase(m_values.begin() + _index);
		}

		void Clear() {
			m_values.clear();
		}

	private:
		std::vector<JSONValue<CharT>> m_values;

		enum class State
		{
			NORMAL,
			VALUE,
		} m_state;
	};
}
