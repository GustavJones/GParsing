#include "GParsing/GParsing.hpp"
#include <iostream>
#include <fstream>

int main(int argc, char *argv[]) {
	GParsing::String<unsigned char> buffer;

  std::fstream f;
  f.open("test5.JPG", std::ios::in | std::ios::binary | std::ios::ate);

  if (f.is_open())
  {
    buffer.Resize(f.tellg());
    f.seekg(f.beg);
    f.read(reinterpret_cast<char*>(buffer.Data()), buffer.Length());
  }

  f.close();

  GParsing::BytesFromBuffer<unsigned char, uint16_t>(buffer, 0);

  GParsing::EXIFImageJPEG<uint8_t> image;
  std::cout << image.Parse(buffer) << std::endl;

	if (image.tags.size() < 1) return 1; 

	auto tag = image.tags[0];
	auto value = tag.CastTo<char>();

	for (const auto &i : value) {
		std::cout << i << std::endl;
	}
  return 0;
}
