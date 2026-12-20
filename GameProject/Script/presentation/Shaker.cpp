#include "Shaker.h"

#include <RandomEngine.h>
#include <Actor.h>
#include <MeshComponent.h>

#include <utility/GameLog.h>
#include <utility/imgui/ImWidgetWrapper.h>

#include <algorithm>


using namespace Tako;


void Shaker::Tick(float deltaTime)
{
    if (!isShaking_) return;

    auto* mesh = GetOwner()->GetComponent<MeshComponent>();
    if (!mesh) return;

    elapsedTime_ += deltaTime;


    if (elapsedTime_ > duration_)
    {
        mesh->SetOffset(baseOffset_);
        isShaking_ = false;
        return;
    }

    Transform transform = baseOffset_;
    transform.translate += UpdateOffset(deltaTime);
    mesh->SetOffset(transform);
}

void Shaker::Shake()
{
    auto* mesh = GetOwner()->GetComponent<MeshComponent>();
    if (!mesh)
    {
        GameLog::Error(*this, "MeshComponent が見つかりません.");
        return;
    }

    if (!isShaking_) baseOffset_ = mesh->GetOffset();

    isShaking_ = true;
    elapsedTime_ = 0.0f;
    stepProgress_ = 0.0f;
    fromDirection_ = {};
    toDirection_ = PickDirection();
}

#ifdef TAKO_EDITOR
bool Shaker::DrawCustomImGui()
{
    if (ImGui::ButtonColored("Shake", ImGui::blueHSV, { 0, 30.0f }))
    {
        Shake();
    }
    return false;
}
#endif // TAKO_EDITOR

Tako::Vector3 Shaker::PickDirection() const
{
    auto rng = RandomEngine::GetInstance();
    return Tako::Vector3(
        rng->GetFloat(-1.0f, 1.0f),
        rng->GetFloat(-1.0f, 1.0f),
        rng->GetFloat(-1.0f, 1.0f)
    );
}

Tako::Vector3 Shaker::UpdateOffset(float deltaTime)
{
    stepProgress_ += frequency_ * deltaTime;

    // 補間の進捗が1.0を超えた場合は、次の補間に移行する
    while (stepProgress_ > 1.0f)
    {
        stepProgress_ -= 1.0f;
        fromDirection_ = toDirection_;
        toDirection_ = PickDirection();
    }

    const Vector3 dir = Vector3::Lerp(fromDirection_, toDirection_, stepProgress_);
    const float envelope = CalcEnvelope();

    return {
        dir.x * axisScale_.x * amplitude_ * envelope,
        dir.y * axisScale_.y * amplitude_ * envelope,
        dir.z * axisScale_.z * amplitude_ * envelope
    };
}

float Shaker::CalcEnvelope() const
{
    const float remaining = duration_ - elapsedTime_;
    
    float attack = 1.0f;
    if (attackTime_ > 0.0f)
    {
        attack = std::min(elapsedTime_ / attackTime_, 1.0f);
    }

    float decay = 1.0f;
    if (decayTime_ > 0.0f)
    {
        decay = std::min(remaining / decayTime_, 1.0f);
    }

    return std::min(attack, decay);
}
