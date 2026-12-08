#pragma once
#include <cmath>
#include <string>
#include "GParsing/JSON/JSONElement.hpp"
#include "GParsing/JSON/JSONWhitespace.hpp"
#include "GParsing/Core/Strings.hpp"

namespace GParsing {
	template <typename CharT> 
	class JSONNumber : public JSONElement<CharT>
	{
	public:
		JSONNumber() : m_number(0) {}
		JSONNumber(const double_t _number) : m_number(_number) {}

		double_t GetNumber() const { return m_number; }
		void SetNumber(double_t _num) { m_number = _num; }

		bool Parse(const GParsing::String<CharT> &_buffer) override {
			size_t index = 0;
			std::string numberString;

			bool isWhitespace = true;
			while (index < _buffer.Length() && isWhitespace)
			{
				switch (static_cast<JSONWhitespace>(_buffer[index]))
				{
				case JSONWhitespace::SPACE:
					index++;
					break;
				case JSONWhitespace::LINEFEED:
					index++;
					break;
				case JSONWhitespace::HORIZONTAL_TAB:
					index++;
					break;
				case JSONWhitespace::CARRIAGE_RETURN:
					index++;
					break;
				default:
					isWhitespace = false;
					break;
				}
			}

			while (index < _buffer.Length() && !isWhitespace)
			{
				switch (static_cast<JSONWhitespace>(_buffer[index]))
				{
				case JSONWhitespace::SPACE:
					isWhitespace = true;
					break;
				case JSONWhitespace::LINEFEED:
					isWhitespace = true;
					break;
				case JSONWhitespace::HORIZONTAL_TAB:
					isWhitespace = true;
					break;
				case JSONWhitespace::CARRIAGE_RETURN:
					isWhitespace = true;
					break;
				default:
					numberString += _buffer[index];
					break;
				}

				index++;
			}

			try
			{
				m_number = std::stod(numberString);
				return true;
			}
			catch (const std::exception&)
			{
				m_number = 0;
				return false;
			}
		}

		bool Serialize(GParsing::String<CharT> &_buffer) override {
			std::string numberString;
			try
			{
				numberString = GParsing::to_string(GetNumber());
			}
			catch (const std::exception&)
			{
				return false;
			}

			_buffer = numberString;

			return true;
		}

		JSONNumber* Copy() const override {
			return new JSONNumber(*this);
		}

		operator double_t() const {
			return m_number;
		}
	private:
		double_t m_number;
	};
}
