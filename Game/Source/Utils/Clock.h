#pragma once 
namespace RocketRace
{
	class Clock {
	public:
		Clock() noexcept;
		int64_t GetTimeCount() const noexcept;
		float GetSecPerCount() const noexcept { return secPerCount; }
		// retourne le temps en millisecondes entre deux count. 
		float GetTimeBetweenCounts(int64_t start, int64_t stop) const noexcept;
	private:
		float secPerCount;
	};
} // namespace RocketRace 