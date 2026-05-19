#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Math/vector2.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <fstream>

namespace GP2D::Pipeline::Texture
{
	struct GP2D_API BitmapTexture
	{
#pragma pack(push, 1)
		struct BMPFileHeader
		{
			uint16_t Identifier; // Should be 0x4D42 (or BM is ASCII)
			uint32_t Size; // Size of file in bytes 
			uint16_t Reserved1;
			uint16_t Reserved2;
			uint32_t Offset; // Starting address of the byte where the bitmap image data can be found
		};

		// TODO: MAke shaders interpret masks as rgba for clarity
		// Each mask is interpreted in the shader in the form of ARGB
		struct BMPExtraBitMasks
		{
			uint32_t red_mask;         // Bit mask for the red channel
			uint32_t green_mask;       // Bit mask for the green channel
			uint32_t blue_mask;        // Bit mask for the blue channel
			uint32_t alpha_mask;       // Bit mask for the alpha channel
		};
#pragma pack(pop)

	private:
		static bool ms_IsInitialized;
	public:
		static std::ifstream s_InputStream;
		static const BMPExtraBitMasks RGBA_MASKS;
		// .bmp files should use this and be interpreted as ABGR (e.g. for a current pixel of 0xff00ffff -> means A0 B0 G15 R15)
		static const BMPExtraBitMasks ABGR_MASKS;

		// Width and height
		Math::Int2 Size;
		// Each 4 or 3 bytes is one full color (rgba or rgb but use color mask)
		unsigned char* p_Colors;
		// Bits per pixel. Only supports 24 or 32 bpp
		unsigned int BitCount;

		BMPFileHeader BitmapFileHeader;
		BITMAPINFOHEADER BitmapInfoHeader;
		BMPExtraBitMasks BitmapExtraBitMasks;

		// Creates null texture
		inline BitmapTexture() : 
			p_Colors(nullptr), BitCount(0), Size{},
			BitmapFileHeader{}, BitmapInfoHeader{}, BitmapExtraBitMasks{}
		{ /*nothing*/ }

		/// <summary>
		/// Holds necessary texture information for the given data
		/// </summary>
		/// <param name="bitCount">24(RGB) or 32(RGBA) bits per pixel</param>
		BitmapTexture(unsigned char* pData, int bitCount, Math::Int2 size, BMPExtraBitMasks masks = RGBA_MASKS) :
			p_Colors(pData), BitCount(bitCount), Size(size),
			BitmapFileHeader{}, BitmapInfoHeader{}, BitmapExtraBitMasks(masks)
		{ /*nothing*/ }
		
		void Release();

		// only reads 24 or 32 bpp rgb or rgba bitmaps
		static BitmapTexture LoadBMPTextureFromFile(const char* fullFilePath);
		
		/// <summary>
		/// 
		/// </summary>
		/// <param name="ppOut">pointer to placeholder for array(not sized or initialized)</param>
		/// <param name="pSizeOut"></param>
		/// <param name="fullFilePath"></param>
		/// <returns>IPipeline::GP_SUCCESS if it successfully loaded the file, IPipeline::GP_FAILURE if it failed</returns>
		static int LoadFile(char** ppOut, long* pSizeOut, const char* fullFilePath, bool print = false, long printOff = 0, long printEnd = 0);
	};
}