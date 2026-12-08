#pragma once
#include <cmath>
#include <cstring>
#include <initializer_list>
#include <limits>
#include <string>
#include <sstream>
#include <vector>

namespace GParsing {
  template<typename number_t>
  std::string to_string(const number_t _num) {
    if (std::isnan(_num)) {
      return "nan";
    }

    if (std::isinf(_num)) {
      return _num < 0 ? "-inf" : "inf";
    }

    std::stringstream ss;
    ss.precision(std::numeric_limits<number_t>::max_digits10);
    ss << _num;

    if (ss.str() == "-0") {
      return "0";
    }

    return ss.str();
  }

	template<typename CharT>
	class String {
	private:
		std::vector<CharT> m_data;
	public:
		String() = default;

		String(const std::vector<CharT> &_str) : m_data(_str) {}

		String(const std::initializer_list<CharT> &_str) : m_data(_str.begin(), _str.end()) {}

		String(const char _str[]) {
			std::string stdString = _str;

			m_data.reserve(stdString.length());

			for (size_t i = 0; i < stdString.length(); i++) {
				m_data.push_back(stdString[i]);
			}
		}

		String(const std::string &_str) {
			m_data.reserve(_str.length());

			for (size_t i = 0; i < _str.length(); i++) {
				m_data.push_back(_str[i]);
			}
		}

		String(const std::wstring &_str) {
			m_data.reserve(_str.length());

			for (size_t i = 0; i < _str.length(); i++) {
				m_data.push_back(_str[i]);
			}
		}

		size_t Length() const { return m_data.size(); }

		const std::vector<CharT> &Vector() const { return m_data; }
		const CharT *Data() const { return m_data.data(); }
		CharT *Data() { return m_data.data(); }

		void Erase(const size_t _index, const size_t _count = 1) { m_data.erase(m_data.begin() + _index, m_data.begin() + _index + _count); }

		void Insert(const size_t _index, const GParsing::String<CharT> &_str) { m_data.insert(m_data.begin() + _index, _str.m_data.begin(), _str.m_data.end()); }
		void Insert(const size_t _index, const CharT _c) { 
			m_data.insert(m_data.begin() + _index, _c); 
		}

		void Append(const CharT _c) { m_data.push_back(_c); }
		void Append(const String &_str) { m_data.insert(m_data.end(), _str.m_data.begin(), _str.m_data.end()); }

		void Trim(const String<CharT> &_trimChars = " ") {
			for (int64_t i = Length() - 1; i > 0; i--) {
				bool found = false;

				for (size_t j = 0; j < _trimChars.Length(); j++) {
					if (m_data[i] == _trimChars[j]) found = true;
				}

				if (found) {
					Erase(i);
				}
				else {
					break;
				}
			}

			for (size_t i = 0; i < Length(); i++) {
				bool found = false;

				for (size_t j = 0; j < _trimChars.Length(); j++) {
					if (m_data[0] == _trimChars[j]) found = true;
				}

				if (found) {
					Erase(0);
				}
				else {
					break;
				}
			}
		}

		/*
		 * Set the length of the string in characters.
		 * Any data contained will be cut off or padded with '\0' bytes.
		 */
		void Resize(const size_t _size) {
			const auto originalSize = m_data.size();

			m_data.resize(_size);

			for (size_t i = originalSize; i < m_data.size(); i++) {
				m_data[i] = '\0';
			}
		}

		/*
		 * If _count == 0, the substring includes everything from _start to the end of this string.
		 */
		String Substring(size_t _start, size_t _count = 0) const {
			String<CharT> output;

			if (_count > 0) {
				while (_count > 0 && _start < m_data.size()) {
					_count--;
					output.Append(m_data[_start++]);
				}
			}
			else {
				while (_start < m_data.size()) {
					output.Append(m_data[_start++]);
				}
			}

			return output;
		}

		bool CaseSensitiveMatch(const String &_cmp) const {
			if (_cmp.Length() != this->Length()) return false;

			for (size_t i = 0; i < this->Length(); i++) {
				if (_cmp[i] != this->operator[](i)) return false;
			}

			return true;
		}

		bool CaseInsensitiveMatch(const String &_cmp) const {
			if (_cmp.Length() != this->Length()) return false;

			for (size_t i = 0; i < this->Length(); i++) {
				if (_cmp[i] == this->operator[](i)) continue;

				if (_cmp[i] > 'A' && _cmp[i] < 'Z') {
					if (_cmp[i] == this->operator[](i) + ('a' - 'A')) return false;
				}
				else if (_cmp[i] > 'a' && _cmp[i] < 'z') {
					if (_cmp[i] != this->operator[](i) - ('a' - 'A')) return false;
				}
				else return false;
			}

			return true;
		}

		CharT &operator[](const size_t _index) { return m_data[_index]; }
		const CharT &operator[](const size_t _index) const { return m_data[_index]; }

		bool operator==(const String &_cmp) const { return this->CaseSensitiveMatch(_cmp); }
		bool operator!=(const String &_cmp) const { return !(this->CaseSensitiveMatch(_cmp)); }
	};
}

template<typename CharT>
std::ostream &operator<<(std::ostream &_stream, const GParsing::String<CharT> &_str) {
	for (size_t i = 0; i < _str.Length(); i++) {
		_stream << _str[i];
	}

	return _stream;
}
