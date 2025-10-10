#include "IRGRClip.h"

float UIRGRClip::GetDurationSeconds() const
{
    float Sum = 0.f;
    for (const FIRGRFrame& F : Frames) { Sum += F.DeltaTime; }
    return Sum;
}

void UIRGRClip::Reset()
{
    Frames.Reset();
    Tags.Reset();
    MapName.Reset();
}

void UIRGRClip::AppendFrame(const FIRGRFrame& Frame)
{
    Frames.Add(Frame);
}