#pragma once
#include "GParsing/EXIF/EXIFImageBase.hpp"
#include "GParsing/EXIF/EXIFDefinitions.hpp"
#include "GParsing/EXIF/EXIFDataType.hpp"
#include "GParsing/EXIF/EXIFTag.hpp"
#include "GParsing/EXIF/EXIFBuffers.hpp"
#include <vector>

namespace GParsing {
	template <typename ByteT>
	class EXIFImageJPEG : public EXIFImageBase<ByteT>
	{
	private:
		bool _IsMarkerValid(const uint16_t _marker) {
			// Doesn't have marker prefix
			if ((_marker & 0xFF00) != 0xFF00)
			{
				return false;
			}

			// Actual 0xFF value in entropy-coded segment
			if ((_marker & 0x00FF) == 0x00)
			{
				return false;
			}

			// Temp value
			if ((_marker & 0x00FF) == 0x01)
			{
				return false;
			}

			// Reserved
			if ((_marker & 0x00FF) >= 0x02 && (_marker & 0x00FF) <= 0xBF)
			{
				return false;
			}

			// Sequences of 0xFF equals a single 0xFF
			if ((_marker & 0x00FF) == 0xFF)
			{
				return false;
			}

			return true;
		}

		uint16_t _ParseMarker(const GParsing::String<ByteT>& _imageBuffer, const size_t _markerIndex) {
			if ((_markerIndex + 1) >= _imageBuffer.Length() - 1)
			{
				return 0;
			}

			return BytesFromBuffer<ByteT, uint16_t>(_imageBuffer, _markerIndex, Endianness::BIG);
		}

		uint16_t _ParseSegmentSize(const GParsing::String<ByteT>& _imageBuffer, const size_t _markerIndex) {
			if (_markerIndex + 3 >= _imageBuffer.Length() - 1)
			{
				return false;
			}

			return BytesFromBuffer<ByteT, uint16_t>(_imageBuffer, _markerIndex + 2, Endianness::BIG) - 2;
		}

		bool _ParseSegmentBuffer(const GParsing::String<ByteT>& _imageBuffer, const size_t _markerIndex, GParsing::String<ByteT>& _markerBuffer) {
			uint16_t size = _ParseSegmentSize(_imageBuffer, _markerIndex);
			if (size <= 0)
			{
				return false;
			}


			_markerBuffer = _imageBuffer.Substring(_markerIndex + 4, size);
			return true;
		}

		bool _ParseNextSegmentIndex(const GParsing::String<ByteT>& _imageBuffer, const size_t _markerIndex, size_t & _nextSegmentIndex) {
			uint16_t size = _ParseSegmentSize(_imageBuffer, _markerIndex);
			if (size <= 0)
			{
				return false;
			}

			_nextSegmentIndex = _markerIndex + size + 4;

			if (_nextSegmentIndex >= _imageBuffer.Length())
				return false;
			else
				return true;
		}

		bool _FindEXIFBuffer(const GParsing::String<ByteT>& _imageBuffer, const size_t _startMarkerIndex, GParsing::String<ByteT>& _exifBuffer) {
			size_t markerIndex = _startMarkerIndex;
			bool found = false;
			while (!found)
			{
				uint16_t marker = _ParseMarker(_imageBuffer, markerIndex);
				if (!_IsMarkerValid(marker))
				{
					return false;
				}

				if (marker != JPEGApplication1Marker)
				{
					if (!_ParseNextSegmentIndex(_imageBuffer, markerIndex, markerIndex))
					{
						return false;
					}
				}
				else
				{
					if (!_ParseSegmentBuffer(_imageBuffer, markerIndex, _exifBuffer))
					{
						return false;
					}

					found = true;
				}
			}

			return found;
		}

		bool _ParseIFD(const GParsing::String<ByteT> &_exifBuffer, const uint16_t _ifdStartOffset, const size_t _ifdEntryCount, Endianness _endianness, uint32_t &_ifdEndOffset) {
			const size_t ENTRY_SIZE = 12;

			uint16_t tagID;
			EXIFDataType dataType;
			size_t totalSize;
			size_t dataTypeSize;
			uint32_t componentsCount;
			GParsing::String<ByteT> data;

			GParsing::String<ByteT> component;
			EXIFTag<ByteT> tag;

			_ifdEndOffset = BytesFromBuffer<unsigned char, uint32_t>(_exifBuffer, _ifdStartOffset + (_ifdEntryCount * ENTRY_SIZE) + 2, _endianness);

			if (_endianness == Endianness::LITTLE)
			{
				for (size_t i = 0; i < _ifdEntryCount; i++)
				{
					GParsing::String<ByteT> entry = _exifBuffer.Substring(_ifdStartOffset + (i * ENTRY_SIZE) + 2, ENTRY_SIZE);

					tagID = BytesFromBuffer<unsigned char, uint16_t>(entry, 0, Endianness::LITTLE);
					dataType = static_cast<EXIFDataType>(BytesFromBuffer<unsigned char, uint16_t>(entry, 2, Endianness::LITTLE));
					dataTypeSize = EXIFDataTypeSizes.at(dataType);
					componentsCount = BytesFromBuffer<unsigned char, uint32_t>(entry, 4, Endianness::LITTLE);
					totalSize = dataTypeSize * componentsCount;
					data = entry.Substring(8);

					tag.SetID(static_cast<EXIFTagNumber>(tagID));

					tag.SetType(dataType);
					component.Resize(dataTypeSize);

					if (totalSize <= 4)
					{
						for (size_t i = 0; i < componentsCount; i++)
						{
							for (size_t j = 0; j < component.Length(); j++)
							{
								component[component.Length() - j - 1] = data[i * dataTypeSize + j];
							}

							tag.AppendComponent(component);
						}

						this->AppendTag(tag);
						tag.ClearComponents();
					}
					else
					{
						uint32_t dataOffset = BytesFromBuffer<unsigned char, uint32_t>(data, 0, Endianness::LITTLE);

						for (size_t i = 0; i < componentsCount; i++)
						{
							for (size_t j = 0; j < component.Length(); j++)
							{
								component[component.Length() - j - 1] = _exifBuffer[dataOffset + (i * dataTypeSize + j)];
							}

							tag.AppendComponent(component);
						}

						this->AppendTag(tag);
						tag.ClearComponents();
					}
				}
			}
			else if (_endianness == Endianness::BIG)
			{
				for (size_t i = 0; i < _ifdEntryCount; i++)
				{
					GParsing::String<ByteT> entry = _exifBuffer.Substring(_ifdStartOffset + (i * ENTRY_SIZE) + 2, ENTRY_SIZE);

					tagID = BytesFromBuffer<unsigned char, uint16_t>(entry, 0, Endianness::BIG);
					dataType = static_cast<EXIFDataType>(BytesFromBuffer<unsigned char, uint16_t>(entry, 2, Endianness::BIG));
					dataTypeSize = EXIFDataTypeSizes.at(dataType);
					componentsCount = BytesFromBuffer<unsigned char, uint32_t>(entry, 4, Endianness::BIG);
					totalSize = dataTypeSize * componentsCount;
					data = entry.Substring(8);

					tag.SetID(static_cast<EXIFTagNumber>(tagID));

					tag.SetType(dataType);
					component.Resize(dataTypeSize);

					if (totalSize <= 4)
					{
						for (size_t i = 0; i < componentsCount; i++)
						{
							for (size_t j = 0; j < component.Length(); j++)
							{
								component[j] = data[i * dataTypeSize + j];
							}

							tag.AppendComponent(component);
						}

						this->AppendTag(tag);
						tag.ClearComponents();
					}
					else
					{
						uint32_t dataOffset = BytesFromBuffer<unsigned char, uint32_t>(data, 0, Endianness::BIG);

						component.Resize(dataTypeSize);

						for (size_t i = 0; i < componentsCount; i++)
						{
							for (size_t j = 0; j < component.Length(); j++)
							{
								component[j] = _exifBuffer[dataOffset + (i * dataTypeSize + j)];
							}

							tag.AppendComponent(component);
						}

						this->AppendTag(tag);
						tag.ClearComponents();
					}
				}
			}
			else
			{
				return false;
			}

			return true;
		}

	public:
		bool Parse(const GParsing::String<ByteT>& _imageBuffer) override {
			this->tags.clear();

			GParsing::String<ByteT> exifBuffer;

			if (_imageBuffer.Length() == 0)
			{
				return false;
			}

			if (_ParseMarker(_imageBuffer, 0) != GParsing::JPEGStartOfImageMarker)
			{
				return false;
			}

			if (!_FindEXIFBuffer(_imageBuffer, 2, exifBuffer))
			{
				return false;
			}

			GParsing::String<ByteT> EXIF_STRING = "Exif";
			EXIF_STRING.Append('\0');
			EXIF_STRING.Append('\0');

			if (!exifBuffer.Substring(0, EXIF_STRING.Length()).CaseSensitiveMatch(EXIF_STRING))
			{
				return false;
			}

			exifBuffer.Erase(0, EXIF_STRING.Length());

			uint32_t IFDOffset;
			uint16_t IFDEntryCount;

			const bool littleEndian = exifBuffer.Substring(0, 2).CaseSensitiveMatch("II");
			const bool bigEndian = exifBuffer.Substring(0, 2).CaseSensitiveMatch("MM");

			if (littleEndian)
			{
				GParsing::String<ByteT> someMarker = "\x2A";
				someMarker.Append('\0');
				if (!exifBuffer.Substring(2, 2).CaseSensitiveMatch(someMarker))
				{
					return false;
				}

				IFDOffset = BytesFromBuffer<unsigned char, uint16_t>(exifBuffer, 4, GParsing::Endianness::LITTLE);

				while (IFDOffset > 0)
				{
					IFDEntryCount = BytesFromBuffer<unsigned char, uint16_t>(exifBuffer, IFDOffset, Endianness::LITTLE);

					if (!_ParseIFD(exifBuffer, IFDOffset, IFDEntryCount, Endianness::LITTLE, IFDOffset))
					{
						return false;
					}
				}

				for (size_t i = 0; i < this->tags.size(); i++)
				{
					if (this->tags[i].GetID() == EXIFTagNumber::EXIFOffset_MainImage)
					{
						if (this->tags[i].GetComponentsCount() == 1)
						{
							IFDOffset = BytesFromBuffer<ByteT, uint32_t>(this->tags[i].GetComponentFromIndex(0), 0, Endianness::BIG);
							break;
						}
					}
				}

				while (IFDOffset > 0)
				{
					IFDEntryCount = BytesFromBuffer<unsigned char, uint16_t>(exifBuffer, IFDOffset, Endianness::LITTLE);

					if (!_ParseIFD(exifBuffer, IFDOffset, IFDEntryCount, Endianness::LITTLE, IFDOffset))
					{
						return false;
					}
				}
			}
			else if (bigEndian)
			{
				if (!exifBuffer.Substring(0, 2).CaseSensitiveMatch("\x00\x2A"))
				{
					return false;
				}

				IFDOffset = BytesFromBuffer<unsigned char, uint16_t>(exifBuffer, 4, Endianness::BIG);

				while (IFDOffset > 0)
				{
					IFDEntryCount = BytesFromBuffer<unsigned char, uint16_t>(exifBuffer, IFDOffset, Endianness::BIG);

					if (!_ParseIFD(exifBuffer, IFDOffset, IFDEntryCount, Endianness::BIG, IFDOffset))
					{
						return false;
					}
				}

				for (size_t i = 0; i < this->tags.size(); i++)
				{
					if (this->tags[i].GetID() == EXIFTagNumber::EXIFOffset_MainImage)
					{
						if (this->tags[i].GetComponentsCount() == 1)
						{
							IFDOffset = BytesFromBuffer<ByteT, uint32_t>(this->tags[i].GetComponentFromIndex(0), 0, Endianness::BIG);
							break;
						}
					}
				}

				while (IFDOffset > 0)
				{
					IFDEntryCount = BytesFromBuffer<unsigned char, uint16_t>(exifBuffer, IFDOffset, Endianness::BIG);

					if (!_ParseIFD(exifBuffer, IFDOffset, IFDEntryCount, Endianness::BIG, IFDOffset))
					{
						return false;
					}
				}
			}
			else
			{
				return false;
			}

			return true;
		}
	};
}
