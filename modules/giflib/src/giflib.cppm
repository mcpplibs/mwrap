// mcpplibs.mwrap.giflib — GIFLIB (reading and writing GIF images), as a C++ module. Every exported name is the
// upstream global of <gif_lib.h>, unchanged; the macros are in the .macros module, re-exported here.
module;
#include <gif_lib.h>

export module mcpplibs.mwrap.giflib;

export import mcpplibs.mwrap.giflib.macros;

// types
export using ::ColorMapObject;
export using ::ExtensionBlock;
export using ::GifByteType;
export using ::GifColorType;
export using ::GifFileType;
export using ::GifImageDesc;
export using ::GifPixelType;
export using ::GifPrefixType;
export using ::GifRecordType;
export using ::GifRowType;
export using ::GifWord;
export using ::GraphicsControlBlock;
export using ::InputFunc;
export using ::OutputFunc;
export using ::SavedImage;

// enumerators
export using ::EXTENSION_RECORD_TYPE;
export using ::IMAGE_DESC_RECORD_TYPE;
export using ::SCREEN_DESC_RECORD_TYPE;
export using ::TERMINATE_RECORD_TYPE;
export using ::UNDEFINED_RECORD_TYPE;

// functions
export using ::DGifCloseFile;
export using ::DGifExtensionToGCB;
export using ::DGifGetCode;
export using ::DGifGetCodeNext;
export using ::DGifGetExtension;
export using ::DGifGetExtensionNext;
export using ::DGifGetGifVersion;
export using ::DGifGetImageDesc;
export using ::DGifGetImageHeader;
export using ::DGifGetLZCodes;
export using ::DGifGetLine;
export using ::DGifGetPixel;
export using ::DGifGetRecordType;
export using ::DGifGetScreenDesc;
export using ::DGifOpen;
export using ::DGifOpenFileHandle;
export using ::DGifOpenFileName;
export using ::DGifSavedExtensionToGCB;
export using ::DGifSlurp;
export using ::EGifCloseFile;
export using ::EGifGCBToExtension;
export using ::EGifGCBToSavedExtension;
export using ::EGifGetGifVersion;
export using ::EGifOpen;
export using ::EGifOpenFileHandle;
export using ::EGifOpenFileName;
export using ::EGifPutCode;
export using ::EGifPutCodeNext;
export using ::EGifPutComment;
export using ::EGifPutExtension;
export using ::EGifPutExtensionBlock;
export using ::EGifPutExtensionLeader;
export using ::EGifPutExtensionTrailer;
export using ::EGifPutImageDesc;
export using ::EGifPutLine;
export using ::EGifPutPixel;
export using ::EGifPutScreenDesc;
export using ::EGifSetGifVersion;
export using ::EGifSpew;
export using ::GifAddExtensionBlock;
export using ::GifApplyTranslation;
export using ::GifBitSize;
export using ::GifDrawBox;
export using ::GifDrawBoxedText8x8;
export using ::GifDrawRectangle;
export using ::GifDrawText8x8;
export using ::GifErrorString;
export using ::GifFreeExtensions;
export using ::GifFreeMapObject;
export using ::GifFreeSavedImages;
export using ::GifMakeMapObject;
export using ::GifMakeSavedImage;
export using ::GifUnionColorMap;

// variables
export using ::GifAsciiTable8x8;
