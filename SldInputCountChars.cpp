#include "SldInputCountChars.h"

#include "SldTextDecoders.h"

ESldError CSldInputCountChars::Init(CSDCReadMy &aData, UInt32 aDataType, UInt32 aAssistType, UInt32 aAssistCount, UInt32 aQAType, UInt32 aListVersion)
{
	ESldError error = CSldInputBase::Init(aData, aDataType, aAssistType, aAssistCount, aQAType, aListVersion);
	if (error != eOK)
		return error;

	if (!m_DecoderData.resize(sld2::default_init, aAssistCount))
		return eMemoryNotEnoughMemory;

	for (UInt32 i = 0; i < aAssistCount; i++)
	{
		auto res = aData.GetResource(aAssistType, i);
		if (res != eOK)
			return res.error();

		error = sld2::decoders::CharCount::check(res.ptr());
		if (error != eOK)
			return error;

		m_DecoderData[i] = res.resource();
	}

	return eOK;
}

ESldError CSldInputCountChars::GetText(UInt32 aDataType, sld2::Span<UInt16> aBuffer, UInt32 *aLength)
{
	if (aDataType >= m_DecoderData.size())
		return eCommonWrongIndex;

	return decode<sld2::decoders::CharCount>(m_DecoderData[aDataType].ptr(), aBuffer, aLength);
}
