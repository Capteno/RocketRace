#pragma once

namespace PM3D
{
    class RenderManager
    {
    private:
        RenderManager() = default;
        ~RenderManager() = default;

        RenderManager(const RenderManager&) = delete;
        RenderManager& operator=(const RenderManager&) = delete;

    public:
        static RenderManager& GetInstance() noexcept {
            static RenderManager instance;
            return instance;
        }

    	void Cleanup() noexcept {
    	}
    };
} // namespace PM3D
