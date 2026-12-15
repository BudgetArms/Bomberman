#pragma once

#include <vector>

#include "Core/EventListener.hpp"
#include "Core/GameObject.hpp"
#include "Core/Observer.hpp"


namespace Game
{
    class BombHandler : public bae::Observer
    {
    public:
        explicit BombHandler(bae::GameObject& owner);
        ~BombHandler() override;

        void Notify(const bae::EventData& eventData, bae::Subject* subject) override;

        virtual void TryPlaceBomb();
        virtual void TryActivateBomb();

    private:
        bool m_bIsEnabled{ true };

    protected:
        virtual void PlaceBomb();
        virtual void ActivateBomb();

        virtual void EnableBombHandler();
        virtual void DisableBombHandler();


        bae::GameObject* m_BombHandlerOwner;
        std::vector<bae::GameObject*> m_PlacedBombs{};
    };
}
