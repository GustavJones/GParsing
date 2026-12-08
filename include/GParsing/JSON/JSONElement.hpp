#pragma once
#include "GParsing/Core/Strings.hpp"

namespace GParsing {
  template <typename CharT>
	class JSONElement
	{
	public:
		virtual ~JSONElement() = default;

		virtual bool Parse(const GParsing::String<CharT>& _buffer) = 0;

		virtual bool Serialize(GParsing::String<CharT>& _buffer) = 0;

		virtual JSONElement* Copy() const = 0;
	};
}
