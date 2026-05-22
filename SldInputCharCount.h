#pragma once
#include "SldInputBase.h"
#include "SldUtil.h"

/// Input class for CharCount compression (method 2)
/// Decodes individual characters using a character table lookup
class CSldInputCharCount : public CSldInputBase
{
public:
	/// Initializes the input stream and loads CharCount decoder table from assist resources
	ESldError Init(CSDCReadMy &aData, UInt32 aDataType, UInt32 aAssistType, UInt32 aAssistCount, UInt32 aQAType, UInt32 aListVersion) override;

	/// Gets text data decoded using CharCount compression
	ESldError GetText(UInt32 aDataType, sld2::Span<UInt16> aBuffer, UInt32 *aLength) override;

private:
	/// Decoder blob: TCountCharMethodHeader + character table
	sld2::DynArray<UInt8> m_decoderData;
};



