#include "GParsing/GParsing.hpp"
#include <string>
#include <iostream>

int main(int argc, char *argv[]) {
	std::string string1 = "    \"This is a test\"     ";

  GParsing::JSONString<char> s;
	std::cout << "JSONString: " << std::endl;
	std::cout << s.Parse(string1) << std::endl;

	GParsing::String<char> buffer;
  s.Serialize(buffer);
  std::cout << s.GetString() << std::endl;
  std::cout << buffer << std::endl;

  std::cout << "--------------" << std::endl;

	std::string string2 = "    true     ";
	std::cout << "JSONExpression: " << std::endl;
  GParsing::JSONExpression<char> exp;
  std::cout << exp.Parse(string2) << std::endl;

  exp.Serialize(buffer);
  std::cout << buffer << std::endl;

  std::cout << "--------------" << std::endl;

	std::cout << "JSONArray: " << std::endl;
	GParsing::String<char> string3 = "   [ 3.23451234, [ true ], [ true ]]     ";
  GParsing::JSONArray<char> a;
  std::cout << a.Parse(string3) << std::endl;

  a.Serialize(buffer);
  std::cout << buffer << std::endl;

  std::cout << "--------------" << std::endl;

	std::cout << "JSONValue: " << std::endl;
  GParsing::String<char> string4 = "   [true, true, true]     ";
  GParsing::JSONValue<char> val;
  std::cout << val.Parse(string4) << std::endl;

  std::cout << "--------------" << std::endl;

	std::cout << "JSONObject: " << std::endl;
	GParsing::String<char> string5 = " { \"Key1\" : [ { \"Hello\": 32.543 }, null, false], \"Key2\" : \"Value2\"}   ";
  GParsing::JSONObject<char> obj;
  std::cout << obj.Parse(string5) << std::endl;

  obj.Serialize(buffer);
  std::cout << buffer << std::endl;
  return 0;
}
