#pragma once
#include <cstdint>















namespace S4League
{
	class s_ptr
	{
	public:
		virtual ~s_ptr();
		virtual void increase_reference_count() = 0;
		virtual void decrease_reference_count() = 0;												//2 || Decrease m_referenceCount
		virtual int32_t get_reference_count() = 0;													//3 || Returns m_referenceCount
		virtual int32_t get_runtime_type_information() = 0;															//4 || Return RTTI Information
		virtual int32_t function5() = 0;															//5 || Returns 0
		virtual int32_t function6() = 0;															//6 || Calls CActor + 20
		virtual int32_t function7() = 0;
	};
}