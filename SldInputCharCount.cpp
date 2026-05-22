#include "SldInputCharCount.h"

#include "SldTextDecoders.h"

ESldError CSldInputCharCount::Init(CSDCReadMy &aData, UInt32 aDataType, UInt32 aAssistType, UInt32 aAssistCount, UInt32 aQAType, UInt32 aListVersion)
{
	ESldError error = CSldInputBase::Init(aData, aDataType, aAssistType, aAssistCount, aQAType, aListVersion);
	if (error != eOK)
		return error;

	auto res = aData.GetResource(aAssistType, 0);
	if (res != eOK)
		return res.error();

	if (!m_decoderData.resize(sld2::default_init, res.size()))
		return eMemoryNotEnoughMemory;

	sldMemCopy(m_decoderData.data(), res.ptr(), res.size());

	return sld2::decoders::CharCount::check(m_decoderData.data());
}

ESldError CSldInputCharCount::GetText(UInt32 aDataType, sld2::Span<UInt16> aBuffer, UInt32 *aLength)
{
	return decode<sld2::decoders::CharCount>(m_decoderData.data(), aBuffer, aLength);
}
