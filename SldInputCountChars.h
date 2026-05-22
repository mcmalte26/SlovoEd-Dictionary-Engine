#pragma once

#include "SldInputBase.h"
#include "SldSDCReadMy.h"

/// Реализация декодирования методом подсчета символов.
class CSldInputCountChars : public CSldInputBase
{
public:
	ESldError Init(CSDCReadMy &aData, UInt32 aDataType, UInt32 aAssistType, UInt32 aAssistCount, UInt32 aQAType, UInt32 aListVersion) override;
	ESldError GetText(UInt32 aDataType, sld2::Span<UInt16> aBuffer, UInt32 *aLength) override;

private:
	sld2::DynArray<CSDCReadMy::Resource> m_DecoderData;
};
