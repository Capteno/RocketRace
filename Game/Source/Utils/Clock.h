#pragma once 
namespace RocketRace
{
	class Clock {
	public:
		Clock() noexcept;
		int64_t GetTimeCount() const noexcept;
		float GetSecPerCount() const noexcept { return m_SecPerCount; }
		// retourne le temps en millisecondes entre deux count. 
		float GetTimeBetweenCounts(int64_t start, int64_t stop) const noexcept;
	private:
		float m_SecPerCount;
	};
} // namespace RocketRace 