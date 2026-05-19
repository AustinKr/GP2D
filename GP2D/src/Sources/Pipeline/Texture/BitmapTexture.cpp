#include "GP2D/Pipeline/Texture/BitmapTexture.h"
#include "GP2D/Pipeline/IPipeline.h"
#include <string>

namespace GP2D::Pipeline::Texture
{
	bool BitmapTexture::ms_IsInitialized = false;
	std::ifstream BitmapTexture::s_InputStream;
	const BitmapTexture::BMPExtraBitMasks BitmapTexture::RGBA_MASKS = 
	{
		0xff000000,
		0x00ff0000,
		0x0000ff00,
		0x000000ff,
	};
	const BitmapTexture::BMPExtraBitMasks BitmapTexture::ABGR_MASKS =
	{
		0x0000ff00,
		0x00ff0000,
		0xff000000,
		0x000000ff,
	};

	void BitmapTexture::Release()
	{
		if (p_Colors == nullptr || BitCount == 0)
			return;
		
		delete[](p_Colors);
		p_Colors = nullptr;
		BitCount = 0;
		Size = {};
	}

	BitmapTexture BitmapTexture::LoadBMPTextureFromFile(const char* fullFilePath)
	{
		BitmapTexture texture = {};
		texture.BitmapExtraBitMasks = ABGR_MASKS;

		char* pData; long dataSize = 0;
		if (LoadFile(&pData, &dataSize, fullFilePath) != IPipeline::GP_SUCCESS)
			return texture;

		// Read bmp file header
		texture.BitmapFileHeader = *reinterpret_cast<BMPFileHeader*>(pData); // size 14 bytes
		if (texture.BitmapFileHeader.Identifier != 0x4D42) // Check for BM in ASCII code
		{
			fprintf(stderr, std::string("-error Failed to identify .bmp file: ").append(fullFilePath).append("\n").c_str());
			return texture;
		}
		int currentDataOffset = 14; // Size 14 bytes

		// Read DIB header
		texture.BitmapInfoHeader = *reinterpret_cast<BITMAPINFOHEADER*>(pData + currentDataOffset); // Those versions of headers that come after BITMAPINFOHEADER only add to the end, so this is the minimum version we need
		texture.Size = Math::Int2(texture.BitmapInfoHeader.biWidth, texture.BitmapInfoHeader.biHeight);
		texture.BitCount = texture.BitmapInfoHeader.biBitCount;
		currentDataOffset += texture.BitmapInfoHeader.biSize; // Add size of dib to offset
		
		// Extra bit masks
		if (texture.BitmapInfoHeader.biSize == sizeof(BITMAPINFOHEADER)) // Extra bit masks only present if bitmapinfoheader is used
			switch (texture.BitmapInfoHeader.biCompression) // BI_BITFIELDS is the only compression(other than 0 or rgb) that is supported
			{
			case BI_RGB:
				break; // Default ARGB
			case BI_BITFIELDS:
			{
				BITMAPINFO info = (BITMAPINFO)texture.BitmapInfoHeader;
				texture.BitmapExtraBitMasks.red_mask = info.bmiColors[0].rgbRed;// >> 8; 4?
				texture.BitmapExtraBitMasks.green_mask = info.bmiColors[0].rgbGreen;// >> 8;
				texture.BitmapExtraBitMasks.blue_mask = info.bmiColors[0].rgbBlue;// >> 8;
				break;
			}
			}
		// Color table is unsupported
		if (texture.BitmapInfoHeader.biClrUsed != 0)
		{
			fprintf(stderr, "-error Color palette is unsupported!\n");
			return texture;
		}

		int rowStride = (texture.BitmapInfoHeader.biBitCount * texture.Size.X + 31) / 32 * 4; // = bitCount / 8 * Size.X
		int colorsSize = rowStride * texture.Size.Y;

		// Read pixel array
		texture.p_Colors = new unsigned char[colorsSize];
		memcpy_s(texture.p_Colors, colorsSize, pData + texture.BitmapFileHeader.Offset, colorsSize);
		
		delete[](pData);
		return texture;
	}

	int BitmapTexture::LoadFile(char** ppOut, long* pSizeOut, const char* fullFilePath,
		bool print, long printOff, long printEnd)
	{
		// Initialize
		if (!ms_IsInitialized)
		{
			s_InputStream = {};
			ms_IsInitialized = true;
		}
		// Open
		s_InputStream.open(fullFilePath, std::ios::binary);
		if (!s_InputStream.is_open())
		{
			fprintf(stderr, std::string("error- Failed to open file path: ").append(fullFilePath).append("\n").c_str());
			*ppOut = nullptr;
			return IPipeline::GP_FAILURE;
		}
		// Get begin, end, and size
		std::streampos begin, end;
		begin = s_InputStream.tellg();;
		end = s_InputStream.seekg(0, std::ios::end).tellg();
		*pSizeOut = end - begin + 1;
		s_InputStream.seekg(0, std::ios::beg);
		// Read
		*ppOut = new char[*pSizeOut];
		s_InputStream.read(*ppOut, *pSizeOut);
		// Close
		s_InputStream.close();

#ifdef _DEBUG
		if (print)
			for (long i = printOff; i < (printEnd == 0 ? *pSizeOut : min(printEnd, *pSizeOut)) - printOff; i++)
			{
				fprintf(stdout, std::string("| ").append(std::to_string((*ppOut)[i])).c_str());
			}
#endif
		return IPipeline::GP_SUCCESS;
	};
}