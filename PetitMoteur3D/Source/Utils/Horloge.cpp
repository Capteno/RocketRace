#include "stdafx.h" 
#include "Utils/Horloge.h" 
namespace PM3D
{
	Horloge::Horloge() noexcept
	{
		LARGE_INTEGER counterFrequency;
		::QueryPerformanceFrequency(&counterFrequency);
		m_SecPerCount = 1.0f / static_cast<float>(counterFrequency.QuadPart);
	}
	int64_t Horloge::GetTimeCount() const noexcept
	{
		LARGE_INTEGER countNumber;
		::QueryPerformanceCounter(&countNumber);
		return countNumber.QuadPart;
	}
	float Horloge::GetTimeBetweenCounts(int64_t start, int64_t stop) const noexcept
	{
		return static_cast<float>(stop - start) * m_SecPerCount;
	}
} // namespace PM3D 