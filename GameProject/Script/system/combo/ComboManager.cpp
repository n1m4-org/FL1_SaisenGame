#include "ComboManager.h"
#include <Actor.h>

#include <event/TimeLimitEvent.h>
#include <event/KamisamaEvent.h>
#include <director/HappyObjectDirector.h>
#include <utility/GameLog.h>


void ComboManager::BeginPlay()
{
    auto pListener = EventListener::GetInstance();
    ssScoreAction_ = pListener->Subscribe<Event::ScoreAction>([this](const Event::ScoreAction& e)
    {
        if (e.action == PointAction::SatisfiedGod)
        {
            AddCombo();
        }
    });

    ssAngry_ = pListener->Subscribe<Event::KamisamaAngry>([this](const Event::KamisamaAngry& e)
    {
        ResetCombo();
    });
}

void ComboManager::EndPlay()
{
    ssScoreAction_.reset();
    ssAngry_.reset();
}

void ComboManager::RequestSpawnHappyObject()
{
    auto view = GetHappyObjectDirector();
    if (!view) return;

    // コンボ数に応じて HappyObject を生成する
    view->Spawn();
}

void ComboManager::RequestDespawnHappyObjectAll()
{
    auto view = GetHappyObjectDirector();
    if (!view) return;

    view->DestroyAll();
}

HappyObjectDirector* ComboManager::GetHappyObjectDirector()
{
    auto actor = GetOwner()->Resolve(viewActor_);
    if (!actor)
    {
        GameLog::Error(*this, "viewActor_ が解決できませんでした");
        return nullptr;
    }

    auto view = actor->GetScript<HappyObjectDirector>();
    if (!view)
    {
        GameLog::Error(*this, "viewActor_ に HappyObjectDirector が見つかりませんでした");
        return nullptr;
    }

    return view;
}

void  ComboManager::AddCombo(uint32_t val)
{
    combo_ += val;
    timeBonusCombo_ += val;
    Sound::Play(GetOwner(), "SE_ComboAdd");
    RequestSpawnHappyObject();
}

void ComboManager::ResetCombo()
{
    if (combo_ > 0)
        Sound::Play(GetOwner(), "SE_ComboBreak");

    combo_ = 0;
    timeBonusCombo_ = 0;
    RequestDespawnHappyObjectAll();
}

void ComboManager::Tick(float deltaTime)
{
    if (!combosPerTimeBonus_ || !timeBonusCombo_) return;

    if (timeBonusCombo_ % combosPerTimeBonus_ == 0)
    {
        // タイムボーナスを送信する
        EventListener::GetInstance()->Publish(Event::ClaimTimeBonus{ timeBonus_ });

        // タイムボーナス用のコンボ数を減らす
        timeBonusCombo_ -= combosPerTimeBonus_;
    }
}
