#pragma once

#include <Script.h>
#include <type/Combo.h>
#include <ActorRef.h>
#include <utility/Sound.h>
#include <optional>

#include <Source/system/EventListener.h>
#include <Source/event/ScoreEvent.h>

class HappyObjectDirector;

TCLASS()
class ComboManager : public Tako::Script
{
    GENERATED_BODY()

public:

    void BeginPlay() override;
    void Tick(float deltaTime) override;
    void EndPlay() override;

    void AddCombo(uint32_t val = 1u);

    // 0 のままのリセットは「途切れた」ではないので鳴らさない
    void ResetCombo();



private:
    // HappyObjectDirector に HappyObject の生成を依頼する
    void RequestSpawnHappyObject();
    void RequestDespawnHappyObjectAll();
    HappyObjectDirector* GetHappyObjectDirector();

    Combo combo_ = 0;
    Combo timeBonusCombo_ = 0;

    TPROPERTY(Edit, Required, ActorWith = "ComboView", Tooltip = "スコア表示用のActor")
    Tako::ActorRef viewActor_;


    std::optional<EventSubscription> ssScoreAction_;
    std::optional<EventSubscription> ssAngry_;

    TPROPERTY(Edit, Tooltip = "タイムボーナスを受け取るのに必要なコンボ数")
    uint32_t combosPerTimeBonus_ = 3;

    TPROPERTY(Edit, Tooltip = "タイムボーナスの加算値")
    float timeBonus_ = 0.0f;
};
