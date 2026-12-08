#pragma once
#include "GParsing/HTML/HTMLToken.hpp"
#include "GParsing/HTML/HTMLElement.hpp"
#include "GParsing/HTML/HTMLDoctype.hpp"
#include "HTMLWhitespace.hpp"
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace GParsing {
const static std::vector<std::string> HTML_VOID_ELEMENTS = {
    "area",  "base", "br",   "col",   "embed",  "hr",    "img",
    "input", "link", "meta", "param", "source", "track", "wbr"};
const static std::vector<std::string> HTML_RAW_TEXT_PARSE_ELEMENTS = {
    "script", "style", "title", "textarea"};

template <typename CharT>
class HTMLDocument {
private:
  HTMLDoctype m_doctypeToken;
  HTMLElement<CharT> * m_rootElement;

  enum class States {
    RawText,
    Text,
    Tag,
    StartTag,
    EndTag,
    DOCTYPE,
    Comment,
    AttributeKey,
    AttributeValueSingleQuoted,
    AttributeValueDoubleQuoted,
    EndOfFile,
  };

  const std::vector<HTMLToken<CharT>> _Tokenize(const GParsing::String<CharT> &_buffer, const std::vector<std::string> &_voidElements, const std::vector<std::string> &_rawTextElements) const {
    States state;
    std::vector<HTMLToken<CharT>> tokens;
    HTMLToken<CharT> token;
    size_t index = 0;
    state = States::Text;

    if (_buffer.Length() == 0) { throw std::runtime_error("Empty buffer"); }

    while (state != States::EndOfFile && index < _buffer.Length()) {
      switch (state) {
      case States::Comment:
        switch (_buffer[index])
        {
        case '>':
          if (_buffer[index - 1] == '-' && _buffer[index - 2] == '-')
          {
            state = States::Text;
            token.Type() = HTMLTokenType::Comment;
						token.Value().Erase(token.Value().Length() - 2, 2);
            tokens.push_back(token);

            token = HTMLToken<CharT>();
          }

          break;
        default:
					token.Value().Append(_buffer[index]);
          break;
        }
        break;

      case States::RawText:
        switch (_buffer[index]) {
        case '<':
          if (_buffer[index + 1] != '/')
          {
						token.Value().Append(_buffer[index]);
            break;
          }

          index++;

          state = States::EndTag;

          if (token.Value().Length() > 0)
          {
            token.Type() = HTMLTokenType::Text;
						token.Value().Trim();
            tokens.push_back(token);

            token = HTMLToken<CharT>();
          }

          break;

        default:
          if (HTMLIsWhitespace(index, _buffer) && token.Value().Length() <= 0)
          {
            break;
          }

          if (_buffer[index] == '\0' || index == _buffer.Length() - 1)
          {
            state = States::EndOfFile;

            if (token.Value().Length() > 0)
            {
              token.Type() = HTMLTokenType::Text;
              tokens.push_back(token);

              token = HTMLToken<CharT>();
            }
          }

					token.Value().Append(_buffer[index]);

          break;
        }
        break;

      case States::Text:
        switch (_buffer[index]) {
        case '<':
          state = States::Tag;

          if (token.Value().Length() > 0)
          {
            token.Type() = HTMLTokenType::Text;
						token.Value().Trim();
            tokens.push_back(token);

            token = HTMLToken<CharT>();
          }

          break;

        default:
          if (HTMLIsWhitespace(index, _buffer) && token.Value().Length() <= 0)
          {
            break;
          }

          if (_buffer[index] == '\0' || index == _buffer.Length() - 1)
          {
            state = States::EndOfFile;

            if (token.Value().Length() > 0)
            {
              token.Type() = HTMLTokenType::Text;
              tokens.push_back(token);

              token = HTMLToken<CharT>();
            }
          }

					token.Value().Append(_buffer[index]);

          break;
        }
        break;

      case States::Tag:
        switch (_buffer[index]) {
        case '!':
          {
						if (_buffer[index + 1] == '-' && _buffer[index + 2] == '-')
						{
							state = States::Comment;
							index += 2;

							break;
						}

						state = States::DOCTYPE;
						index++;

            const GParsing::String<CharT> doctypeIdentifier = "DOCTYPE";
						const GParsing::String<CharT> compare = _buffer.Substring(index, doctypeIdentifier.Length());

						if (!compare.CaseInsensitiveMatch(doctypeIdentifier)) {
							throw std::runtime_error("Doctype start tag found but string missing");
						}

						index += compare.Length();


            if (!HTMLIsWhitespace(index, _buffer)) {
              throw std::runtime_error("No whitespace after Doctype identifier");
            }

            index--;
          }

          break;
        case '/':
          state = States::EndTag;
          break;

        default:
          if (HTMLIsWhitespace(index, _buffer))
          {
            break;
          }

          state = States::StartTag;
          index--;
          break;
        }
        break;

      case States::DOCTYPE:
        switch (_buffer[index]) {
          case '>':
            state = States::Text;
            token.Type() = HTMLTokenType::Doctype;
						token.Value().Trim();

            tokens.push_back(token);
            token = HTMLToken<CharT>();
            break;
          default:
						token.Value().Append(_buffer[index]);
            break;
        }
        break;

      case States::StartTag:
        switch (_buffer[index])
        {
          case '>':

            state = States::Text;
            token.Type() = HTMLTokenType::StartTag;
						token.Value().Trim();

            for (const GParsing::String<CharT> rawTextElement : _rawTextElements)
            {
							if (rawTextElement.CaseInsensitiveMatch(token.Value())) {
                state = States::RawText;
							}
            }

            tokens.push_back(token);
            token = HTMLToken<CharT>();
            break;

          case '/':
            token.AddFlag(HTMLTokenFlag::StartTagAutoClosing);
            break;

          case '=':
          {
            const size_t delimiterIndex = index;

            bool stop = false;
            bool found = false;
            while (!stop && index >= 0)
            {
              index--;

              if (!HTMLIsWhitespace(index, _buffer))
              {
                found = true;
              }

              if (HTMLIsWhitespace(index, _buffer) && found)
              {
                stop = true;
              }
            }

            const size_t attributeSize = delimiterIndex - index;

						token.Value().Erase(token.Value().Length() - attributeSize, attributeSize);

            state = States::AttributeKey;

            token.Type() = HTMLTokenType::StartTag;
						token.Value().Trim();

            tokens.push_back(token);
            token = HTMLToken<CharT>();
            break;
          }
          default:
						token.Value().Append(_buffer[index]);
            break;
        }
        break;
      
      case States::EndTag:
        switch (_buffer[index])
        {
        case '>':
          state = States::Text;

          token.Type() = HTMLTokenType::EndTag;
					token.Value().Trim();
          tokens.push_back(token);

          token = HTMLToken<CharT>();
          break;
        default:
					token.Value().Append(_buffer[index]);
          break;
        }
        break;

      case States::AttributeKey:
        switch (_buffer[index])
        {
        case '\'':
        {
          state = States::AttributeValueSingleQuoted;

          for (int64_t i = token.Value().Length() - 1; i >= 0; i--)
          {
            if (token.Value()[i] == '=')
            {
							token.Value()[i] = ' ';
            }

            if (!HTMLIsWhitespace(i, token.Value()))
            {
              break;
            }
          }

          token.Type() = HTMLTokenType::Attribute;
					token.Value().Trim();
          tokens.push_back(token);

          token = HTMLToken<CharT>();
          break;
        }
        case '"':
          state = States::AttributeValueDoubleQuoted;

          for (int64_t i = token.Value().Length() - 1; i >= 0; i--)
          {
            if (token.Value()[i] == '=')
            {
							token.Value()[i] = ' ';
            }

            if (!HTMLIsWhitespace(i, token.Value()))
            {
              break;
            }
          }

          token.Type() = HTMLTokenType::Attribute;
					token.Value().Trim();
          tokens.push_back(token);

          token = HTMLToken<CharT>();
          break;

        case '/':
        {
          index++;
          while (HTMLIsWhitespace(index, _buffer))
          {
            index++;
          }

          if (_buffer[index] != '>')
          {
            throw std::runtime_error("Arguments following self closing tag symbol or tag not closed");
          }

          int64_t tokenIndex = tokens.size() - 1;
          while ((tokens[tokenIndex].Type() == HTMLTokenType::Attribute || tokens[tokenIndex].Type() == HTMLTokenType::AttributeValue) && tokenIndex >= 0)
          {
            tokenIndex--;
          }

          //if (tokenIndex < 0 || tokens[tokenIndex].Type() != HTMLTokenType::StartTag)
          //{
          //  throw std::runtime_error("Error in token order. Start tag not before Attribute tokens.");
          //}

          if (tokenIndex >= 0 && tokens[tokenIndex].Type() == HTMLTokenType::StartTag)
          {
            tokens[tokenIndex].AddFlag(HTMLTokenFlag::StartTagAutoClosing);
          }

          state = States::Text;

          break;
        }
        case '>':
        {
          state = States::Text;

          int64_t tokenIndex = tokens.size() - 1;
          while ((tokens[tokenIndex].Type() == HTMLTokenType::Attribute || tokens[tokenIndex].Type() == HTMLTokenType::AttributeValue) && tokenIndex >= 0)
          {
            tokenIndex--;
          }

          //if (tokenIndex < 0 || tokens[tokenIndex].Type() != HTMLTokenType::StartTag)
          //{
          //  throw std::runtime_error("Error in token order. Start tag not before Attribute tokens.");
          //}

          if (tokenIndex >= 0 && tokens[tokenIndex].Type() == HTMLTokenType::StartTag)
          {
            for (const GParsing::String<CharT> rawTextElement : _rawTextElements)
            {
							if (rawTextElement.CaseInsensitiveMatch(tokens[tokenIndex].Value())) {
                state = States::RawText;
							}
            }
          }

          break;
        }
        default:
          if (HTMLIsWhitespace(index, _buffer) && token.Value().Length() <= 0)
          {
            break;
          }

					token.Value().Append(_buffer[index]);
          break;
        }
        break;

      case States::AttributeValueSingleQuoted:
        switch (_buffer[index])
        {
        case '\'':
          state = States::AttributeKey;
          token.Type() = HTMLTokenType::AttributeValue;
					token.Value().Trim();
          tokens.push_back(token);

          token = HTMLToken<CharT>();
          break;

        default:
					token.Value().Append(_buffer[index]);
          break;
        }
        break;

      case States::AttributeValueDoubleQuoted:
        switch (_buffer[index])
        {
        case '"':
          state = States::AttributeKey;
          token.Type() = HTMLTokenType::AttributeValue;
					token.Value().Trim();
          tokens.push_back(token);

          token = HTMLToken<CharT>();
          break;

        default:
					token.Value().Append(_buffer[index]);
          break;
        }
        break;
      }

      index++;
    }

    for (size_t index = 0; index < tokens.size(); index++)
    {
      std::string tokenName;

      for (size_t tokenIndex = 0; tokenIndex < tokens[index].Value().Length(); tokenIndex++)
      {
        tokenName += tokens[index].Value()[tokenIndex];
      }

      for (size_t voidElementIndex = 0; voidElementIndex < _voidElements.size(); voidElementIndex++)
      {
        if (tokenName == _voidElements[voidElementIndex])
        {
          tokens[index].AddFlag(HTMLTokenFlag::StartTagAutoClosing);
        }
      }
    }

    return tokens;
  }

  void _BuildTree(const std::vector<HTMLToken<CharT>> &_tokens) {
    bool foundDoctype = false;
    size_t doctypeTokenIndex = 0, rootTokenIndex = 0;

    if (_tokens.size() <= 0)
    {
      throw std::runtime_error("Empty token array");
    }

    for (size_t index = 0; index < _tokens.size(); index++)
    {
      const HTMLToken<CharT> &token = _tokens[index];

      if (token.Type() == HTMLTokenType::Doctype)
      {
        foundDoctype = true;
        m_doctypeToken.Parse(token);
        doctypeTokenIndex = index;
        break;
      }
    }

    if (m_doctypeToken.root == "")
    {
      m_doctypeToken.root = "html";
    }

    for (size_t index = 0; index < _tokens.size(); index++)
    {
      const HTMLToken<CharT>& token = _tokens[index];
      std::string tokenString;

      for (size_t tokenIndex = 0; tokenIndex < token.Value().Length(); tokenIndex++)
      {
        tokenString += token.Value()[tokenIndex];
      }

      if (token.Type() == HTMLTokenType::StartTag && tokenString == m_doctypeToken.root)
      {
        if (index >= doctypeTokenIndex)
        {
          rootTokenIndex = index;
        }
        break;
      }
    }

    delete m_rootElement;
    m_rootElement = new HTMLElement<CharT>();
    m_rootElement->ParseFromTokens(_tokens, rootTokenIndex);
  }

  void _SerializeElement(GParsing::String<CharT>& _buffer, const HTMLElement<CharT>* const _element, const size_t _indentLevel, const GParsing::String<CharT> &_indentCharacters) const {
    for (size_t indent = 0; indent < _indentLevel; indent++)
    {
      for (size_t indentIndex = 0; indentIndex < _indentCharacters.Length(); indentIndex++)
      {
        _buffer.Append(_indentCharacters[indentIndex]);
      }
    }

    _buffer.Append('<');

    for (size_t nameIndex = 0; nameIndex < _element->GetName().Length(); nameIndex++)
    {
      _buffer.Append(_element->GetName()[nameIndex]);
    }

    if (_element->GetArgumentCount() > 0)
    {
      for (size_t argumentIndex = 0; argumentIndex < _element->GetArgumentCount(); argumentIndex++)
      {
        const HTMLArgument<CharT>* argument = _element->GetArgument(argumentIndex);

        _buffer.Append(' ');

        for (size_t keyIndex = 0; keyIndex < argument->GetKeySize(); keyIndex++)
        {
          _buffer.Append(argument->GetKey()[keyIndex]);
        }

        _buffer.Append('=');
        _buffer.Append('\"');

        for (size_t valueIndex = 0; valueIndex < argument->GetValueSize(); valueIndex++)
        {
          _buffer.Append(argument->GetValue()[valueIndex]);
        }

        _buffer.Append('\"');
      }
    }

    if (_element->GetAutoClosing())
    {
      _buffer.Append('/');
    }

    _buffer.Append('>');

    for (size_t valueIndex = 0; valueIndex < _element->GetValuesAmount(); valueIndex++)
    {
      _buffer.Append('\n');

      bool isChildObject = false;
      const auto value = _element->GetValueAtIndex(valueIndex);
      const size_t valueLen = value.Length();

      if (valueLen <= 0)
      {
        continue;
      }

      if (value[0] == '\0')
      {
        isChildObject = true;
      }

      if (!isChildObject)
      {
        for (size_t indent = 0; indent < _indentLevel; indent++)
        {
          for (size_t indentIndex = 0; indentIndex < _indentCharacters.Length(); indentIndex++)
          {
            _buffer.Append(_indentCharacters[indentIndex]);
          }
        }

        for (size_t index = 0; index < valueLen; index++)
        {
          _buffer.Append(value[index]);
        }
      }

      else
      {
        std::string childIndexString;

        for (size_t index = 1; index < valueLen; index++)
        {
          childIndexString += value[index];
        }

        size_t childIndex = std::stoul(childIndexString);

        _SerializeElement(_buffer, _element->GetChild(childIndex), _indentLevel + 1, _indentCharacters);
      }
    }

    if (!_element->GetAutoClosing())
    {
      _buffer.Append('\n');

      for (size_t indent = 0; indent < _indentLevel; indent++)
      {
        for (size_t indentIndex = 0; indentIndex < _indentCharacters.Length(); indentIndex++)
        {
          _buffer.Append(_indentCharacters[indentIndex]);
        }
      }

      _buffer.Append('<');
      _buffer.Append('/');

      for (size_t nameIndex = 0; nameIndex < _element->GetName().Length(); nameIndex++)
      {
        _buffer.Append(_element->GetName()[nameIndex]);
      }
      _buffer.Append('>');
    }
  }

public:
  HTMLDocument() noexcept : m_rootElement(nullptr) {};

  HTMLDocument(HTMLDocument&& _doc) noexcept : m_rootElement(_doc.m_rootElement), m_doctypeToken(_doc.m_doctypeToken) {
    _doc.m_rootElement = nullptr;
    _doc.m_doctypeToken = HTMLDoctype();
  }

  HTMLDocument(const HTMLDocument& _doc) noexcept : m_doctypeToken(_doc.m_doctypeToken), m_rootElement(_doc.m_rootElement ? new HTMLElement<CharT>(*_doc.m_rootElement) : nullptr) {  }

  HTMLDocument& operator=(HTMLDocument&& _doc) noexcept {
    if (this == &_doc)
    {
      return *this;
    }

    delete m_rootElement;
    m_rootElement = _doc.m_rootElement;
    _doc.m_rootElement = nullptr;

    m_doctypeToken = _doc.m_doctypeToken;
    _doc.m_doctypeToken = HTMLDoctype();

    return *this;
  }

  HTMLDocument& operator=(const HTMLDocument& _doc) noexcept {
    if (this == &_doc)
    {
      return *this;
    }

    delete m_rootElement;
    m_rootElement = _doc.m_rootElement ? new HTMLElement<CharT>(*_doc.m_rootElement) : nullptr;

    m_doctypeToken = _doc.m_doctypeToken;

    return *this;
  }

  ~HTMLDocument() noexcept {
    delete m_rootElement;
  }

  void Parse(const GParsing::String<CharT> &_buffer, const std::vector<std::string> &_voidElements = GParsing::HTML_VOID_ELEMENTS, const std::vector<std::string>& _rawTextElements = GParsing::HTML_RAW_TEXT_PARSE_ELEMENTS) {
    std::vector<HTMLToken<CharT>> tokens;
    tokens = _Tokenize(_buffer, _voidElements, _rawTextElements);

    //for (size_t index = 0; index < tokens.size(); index++)
    //{
    //  std::cout << '\"';
    //  for (size_t tokenCharIndex = 0; tokenCharIndex < tokens[index].Size(); tokenCharIndex++)
    //  {
    //    std::cout << tokens[index].GetCharacter(tokenCharIndex);
    //  }

    //  std::cout << '\"';

    //  std::cout << '\t' << "Type: ";

    //  std::cout << (uint32_t)tokens[index].Type();

    //  std::cout << '\t' << "Flags:";
    //  for (const auto& flag : tokens[index].GetFlags())
    //  {
    //    std::cout << ' ' << (uint32_t)flag;
    //  }
    //  std::cout << std::endl;
    //}

    _BuildTree(tokens);
  }

	GParsing::String<CharT> Serialize(const GParsing::String<CharT> &_indentCharacters) const {
    GParsing::String<CharT> output;

    if (m_doctypeToken.IsValid())
    {
      const std::string doctypeIdentifier = "<!DOCTYPE";

      for (const CharT& c: doctypeIdentifier)
      {
        output.Append(c);
      }

      output.Append(' ');

      for (const CharT& c : m_doctypeToken.root)
      {
        output.Append(c);
      }

      output.Append(' ');

      for (const CharT& c : m_doctypeToken.publicity)
      {
        output.Append(c);
      }

      output.Append(' ');

      for (const CharT& c : m_doctypeToken.declaration)
      {
        output.Append(c);
      }

      output.Append('>');
      output.Append('\n');
    }

    const HTMLElement<CharT>* root = GetRootElement();
    _SerializeElement(output, root, 0, _indentCharacters);

    output.Append('\0');

    return output;
  }

  HTMLElement<CharT>* GetRootElement() {
    return m_rootElement;
  }

  const HTMLElement<CharT>* GetRootElement() const {
    return m_rootElement;
  }

  HTMLDoctype& GetDoctype() { return m_doctypeToken; }

  const HTMLDoctype& GetDoctype() const { return m_doctypeToken; }
};
} // namespace GParsing
