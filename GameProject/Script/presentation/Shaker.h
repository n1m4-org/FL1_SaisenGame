#pragma once

#include <Script.h>
#include <Transform.h>
#include <Vector3.h>

TCLASS()
class Shaker : public Tako::Script
{
    GENERATED_BODY()

public:
    void Tick(float deltaTime) override;

    #ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
    #endif // TAKO_EDITOR


    void Shake();

    void SetAxisScale(const Tako::Vector3& axisScale) { axisScale_ = axisScale; }
    void SetAmplitude(float amplitude) { amplitude_ = amplitude; }
    void SetFrequency(float frequency) { frequency_ = frequency; }
    void SetDuration(float duration) { duration_ = duration; }
    void SetAttackTime(float attackTime) { attackTime_ = attackTime; }
    void SetDecayTime(float decayTime) { decayTime_ = decayTime; }

private:
    Tako::Vector3 PickDirection() const;
    Tako::Vector3 UpdateOffset(float deltaTime);
    float CalcEnvelope() const;

    TPROPERTY(Edit, Tooltip = "揺れの軸方向のスケール")
    Tako::Vector3 axisScale_ = { 1.0f, 1.0f, 1.0f };

    TPROPERTY(Edit, Tooltip = "揺れの振幅")
    float amplitude_ = 0.1f;

    TPROPERTY(Edit, Tooltip = "揺れの周波数")
    float frequency_ = 20.0f;

    TPROPERTY(Edit, Tooltip = "揺れの持続時間")
    float duration_ = 0.5f;

    TPROPERTY(Edit, Tooltip = "揺れが最大になるまでの時間（秒）")
    float attackTime_ = 0.0f;

    TPROPERTY(Edit, Tooltip = "揺れが最小になるまでの時間（秒）")
    float decayTime_ = 0.0f;

    /// 変数

    // 揺れ中かどうか
    bool isShaking_ = false;

    // 経過時間
    float elapsedTime_ = 0.0f;

    // 揺れ開始前にメッシュに設定されていたオフセット
    Tako::Transform baseOffset_ = {};

    // 向かう方向（各軸 -1〜1）
    Tako::Vector3 toDirection_ = {};

    // 現在の方向（各軸 -1〜1）
    Tako::Vector3 fromDirection_ = {};

    // 現在の補間の進捗（0.0～1.0）
    float stepProgress_ = 0.0f;
};
