#pragma once
#include "GP2D/dllClause.h"
#include "GP2D/Math/vector2.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <fstream>
#include <string>
#include <minwindef.h>

namespace GP2D::Pipeline
{
	struct GP2D_API Texture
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
		// Interpreted as ABGR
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

		Math::Int2 Size;
		// Each 4 or 3 bytes is one full color (rgba or rgb but use color mask)
		unsigned char* p_Colors;
		unsigned int ColorsSize; // Size in bytes of array

		BMPFileHeader BitmapFileHeader;
		BITMAPINFOHEADER BitmapInfoHeader;
		BMPExtraBitMasks BitmapExtraBitMasks;

		// Creates null texture
		inline Texture() : p_Colors(nullptr), ColorsSize(0), Size{}, BitmapFileHeader{}, BitmapInfoHeader{}, BitmapExtraBitMasks{}
		{
			/*nothing*/
		}
		// Holds texture information
		inline Texture(unsigned char* pData, int byteCount) : p_Colors(pData), ColorsSize(byteCount), Size{}, BitmapFileHeader{}, BitmapInfoHeader{}, BitmapExtraBitMasks{}
		{
			/*nothing*/
		}

		void Release();

		// only reads 24 or 32 bpp rgb or rgba bitmaps
		static Texture LoadBMPTextureFromFile(const char* fullFilePath);
		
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