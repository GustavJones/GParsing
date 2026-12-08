#pragma once
#include "GParsing/JSON/JSONWhitespace.hpp"
#include "GParsing/JSON/JSONElement.hpp"
#include "GParsing/Core/Strings.hpp"
#include <string>
#include <vector>
#include <utility>

namespace GParsing {
	enum class JSONExpressionType
	{
		Unknown = -2,
		Null = -1,
		False = 0,
		True = 1,
	};

	static const std::vector<std::pair<std::string, JSONExpressionType>>
			JSONExpressionDefinitions = {
				{"true", JSONExpressionType::True},
			  {"false", JSONExpressionType::False},
			  {"null", JSONExpressionType::Null}};

	template <typename CharT>
	class JSONExpression : public JSONElement<CharT>
	{
	public:
		JSONExpression(const JSONExpressionType _type) : m_type(_type) {}
		JSONExpression() : m_type(JSONExpressionType::Unknown) {};
		JSONExpression(const JSONExpression<CharT>& _exp) = default;
		JSONExpression(JSONExpression<CharT>&& _exp) = default;

		JSONExpression& operator=(const JSONExpression<CharT>& _exp) = default;
		JSONExpression& operator=(JSONExpression<CharT>&& _exp) = default;

		bool Parse(const GParsing::String<CharT> &_expression) override {
			GParsing::String<CharT> expressionModified = _expression;

			expressionModified.Trim({
				static_cast<CharT>(JSONWhitespace::SPACE),
				static_cast<CharT>(JSONWhitespace::LINEFEED),
				static_cast<CharT>(JSONWhitespace::HORIZONTAL_TAB),
				static_cast<CharT>(JSONWhitespace::CARRIAGE_RETURN),
			});

			for (size_t i = 0; i < JSONExpressionDefinitions.size(); i++)
			{
				if (JSONExpressionDefinitions[i].first.length() != expressionModified.Length())
				{
					continue;
				}

				if (!expressionModified.CaseInsensitiveMatch(JSONExpressionDefinitions[i].first))
				{
					continue;
				}

				m_type = JSONExpressionDefinitions[i].second;
				return true;
			}

			return false;
		}

		bool Serialize(GParsing::String<CharT>& _buffer) override {
			for (size_t i = 0; i < JSONExpressionDefinitions.size(); i++)
			{
				if (m_type == JSONExpressionDefinitions[i].second)
				{
					_buffer.Resize(JSONExpressionDefinitions[i].first.length());
					
					for (size_t j = 0; j < JSONExpressionDefinitions[i].first.length(); j++)
					{
						_buffer[j] = JSONExpressionDefinitions[i].first[j];
					}

					return true;
				}
			}

			_buffer.Resize(0);
			return false;
		}

		JSONExpression* Copy() const override {
			return new JSONExpression(*this);
		}

		JSONExpressionType GetExpression() const
		{
			return m_type;
		}

		void SetExpression(const JSONExpressionType _expression) {
			m_type = _expression;
		}
	private:

		JSONExpressionType m_type;
		
	};
}
