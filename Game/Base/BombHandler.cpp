#include "BombHandler.hpp"

#include "Events.hpp"
#include "Core/Logger.hpp"
#include "Core/Scene.hpp"

#include "Base/CommonManagerVariables.hpp"
#include "Components/BombComponent.hpp"
#include "Components/HitboxComponent.hpp"
#include "Managers/LevelManager.hpp"
#include "Managers/SceneManager.hpp"


using namespace Game;


BombHandler::BombHandler(bae::GameObject& owner) :
    m_BombHandlerOwner{ &owner }
{
}

BombHandler::~BombHandler()
{
    for(const auto* bomb : m_PlacedBombs)
    {
        if(!bomb)
        {
            continue;
        }

        if(auto* bombComp = bomb->GetComponent<BombComponent>())
        {
            bombComp->RemoveObserver(this);
        }
    }
}

void BombHandler::Notify(const bae::EventData& eventData, bae::Subject* subject)
{
    const Events event = GetEvent(eventData.Hash);
    if(event != Events::BombExplosion)
    {
        return;
    }

    bae::GameObject* placedBomb = subject->GetGameObject();
    if(!placedBomb)
    {
        bae::Logger::LogError("Placed Bomb is invalid");
        return;
    }

    std::erase(m_PlacedBombs, placedBomb);
}

void BombHandler::TryPlaceBomb()
{
    if(!m_bIsEnabled)
    {
        return;
    }

    if(static_cast<int>(m_PlacedBombs.size()) >= LevelManager::GetInstance().GetNrBombsAllowContinuously())
    {
        return;
    }

    PlaceBomb();
}

void BombHandler::TryActivateBomb()
{
    if(!m_bIsEnabled)
    {
        return;
    }

    if(!LevelManager::GetInstance().HasBombRemoteControl())
    {
        return;
    }

    if(m_PlacedBombs.empty())
    {
        return;
    }

    if(!m_PlacedBombs[0])
    {
        bae::Logger::LogWarning("First Placed Bomb is Invalid");
        return;
    }

    ActivateBomb();
}

void BombHandler::EnableBombHandler()
{
    m_bIsEnabled = true;
}

void BombHandler::DisableBombHandler()
{
    m_bIsEnabled = false;
}

void BombHandler::PlaceBomb()
{
    bae::Scene* scene = bae::SceneManager::GetInstance().GetScene(g_LevelSceneName.data());

    const auto& levelManager = LevelManager::GetInstance();

    const glm::vec2 position                = m_BombHandlerOwner->GetWorldLocation();
    const bae::Graphs::GridPosition gridPos = levelManager.GetGridComponent()->GetClosestValidNodePosition(position);

    auto bomb = std::make_unique<bae::GameObject>("Bomb");
    bomb->SetWorldLocation(levelManager.ToPosition(gridPos));
    bomb->SetWorldScale({ LevelManager::m_GlobalScale, LevelManager::m_GlobalScale });


    const glm::vec2 hitboxDimension = levelManager.GetHitboxDimension();
    const glm::vec2 offset          = -hitboxDimension / 2.f;

    bomb->AddComponent<HitboxComponent>(*bomb, hitboxDimension, offset);
    bomb->GetComponent<HitboxComponent>()->SetVisibility(false);

    bomb->AddComponent<BombComponent>(*bomb, *m_BombHandlerOwner);

    auto* bombComp = bomb->GetComponent<BombComponent>();
    bombComp->AddObserver(static_cast<BombHandler*>(this));

    m_PlacedBombs.push_back(bomb.get());
    scene->Add(std::move(bomb));
}

void BombHandler::ActivateBomb()
{
    const bae::GameObject* oldestBomb = m_PlacedBombs.front();
    if(!oldestBomb)
    {
        bae::Logger::LogWarning("First placed bomb is invalid");
        return;
    }
    oldestBomb->GetComponent<BombComponent>()->Explode();
}
