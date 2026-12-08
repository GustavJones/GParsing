#pragma once
#include "GParsing/HTML/HTMLElement.hpp"
#include "HTMLWhitespace.hpp"
#include <string>

namespace GParsing {
	class HTMLDoctype
	{
	private:
		enum class State
		{
			Root,
			Publicity,
			Declaration
		};

	public:
		std::string root;
		std::string publicity;
		std::string declaration;
		
		template <typename CharT>
		void Parse(const GParsing::HTMLToken<CharT>& _element) {
			if (_element.Type() != HTMLTokenType::Doctype)
			{
				throw std::runtime_error("Not a doctype token");
			}

			root = "";
			publicity = "";
			declaration = "";

			State state = State::Root;
			size_t index = 0;

			while (index < _element.Value().Length())
			{
				switch (state)
				{
				case GParsing::HTMLDoctype::State::Root:
					if (HTMLIsWhitespace(index, _element.Value()))
					{
						state = State::Publicity;

						while (index < _element.Value().Length() && HTMLIsWhitespace(index, _element.Value()))
						{
							index++;
						}

						index--;

						break;
					}
					else
					{
						root += _element.Value()[index];
					}

					break;
				case GParsing::HTMLDoctype::State::Publicity:
					if (HTMLIsWhitespace(index, _element.Value()))
					{
						state = State::Declaration;

						while (index < _element.Value().Length() && HTMLIsWhitespace(index, _element.Value()))
						{
							index++;
						}

						index--;

						break;
					}
					else
					{
						publicity += _element.Value()[index];
					}

					break;
				case GParsing::HTMLDoctype::State::Declaration:
					if (HTMLIsWhitespace(index, _element.Value()))
					{
						break;
					}

					declaration += _element.Value()[index];
					break;
				}

				index++;
			}
		}

		bool IsValid() const {
			if (root != "")
			{
				return true;
			}
			else
			{
				return false;
			}
		}
	};
}
