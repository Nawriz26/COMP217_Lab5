/*
** File              : MagicalOrbActor.cpp
** Course            : COMP217 - C++ Game Development
** Assignment        : Lab #5
** Description       : Implements MagicalOrbActor runtime behaviors.
*/

#include "MagicalOrbActor.h"
#include "Engine/World.h"   // For GetWorld()->GetTimeSeconds()
#include "Math/UnrealMathUtility.h"

AMagicalOrbActor::AMagicalOrbActor()
{
    PrimaryActorTick.bCanEverTick = true;

    // Root
    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    RootComponent = Root;

    // Mesh
    OrbMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OrbMesh"));
    OrbMesh->SetupAttachment(Root);

    // Light
    OrbLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("OrbLight"));
    OrbLight->SetupAttachment(Root);
    OrbLight->Intensity = 5000.f;
    OrbLight->bUseInverseSquaredFalloff = false; // smoother “magical” glow

    // Defaults
    RotationRate = FRotator(0.f, 90.f, 0.f);
    PulseSpeed = 2.f;

    DynamicMaterial = nullptr;
}

void AMagicalOrbActor::BeginPlay()
{
    Super::BeginPlay();

    // Create dynamic material instance (must have a material on element 0)
    if (OrbMesh && OrbMesh->GetMaterial(0))
    {
        DynamicMaterial = OrbMesh->CreateDynamicMaterialInstance(0);
    }

    UE_LOG(LogTemp, Warning, TEXT("Magical Orb spawned at %s"), *GetActorLocation().ToString());
}

void AMagicalOrbActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 1) Rotate actor continuously
    AddActorLocalRotation(RotationRate * DeltaTime);

    // 2) Pulse light intensity
    if (OrbLight && GetWorld())
    {
        const float Time = GetWorld()->GetTimeSeconds();
        const float NewIntensity = 3000.f + 2000.f * FMath::Sin(Time * PulseSpeed);
        OrbLight->SetIntensity(NewIntensity);
    }

    // 3) Cycle mesh color (requires material parameter named "BaseColor")
    if (DynamicMaterial && GetWorld())
    {
        const float Time = GetWorld()->GetTimeSeconds();

        // Hue cycles 0..360, then convert to 0..255 for HSV8
        const float HueDegrees = FMath::Fmod(Time * 50.f, 360.f);
        const uint8 HueByte = static_cast<uint8>((HueDegrees / 360.f) * 255.f);

        const FLinearColor NewColor = FLinearColor::MakeFromHSV8(HueByte, 255, 255);
        DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), NewColor);
    }
}

void AMagicalOrbActor::ToggleLight(bool bEnable)
{
    if (OrbLight)
    {
        OrbLight->SetVisibility(bEnable);
    }
}

void AMagicalOrbActor::SetRotationRate(FRotator NewRate)
{
    RotationRate = NewRate;
}

void AMagicalOrbActor::SetOrbColor(FLinearColor NewColor)
{
    if (DynamicMaterial)
    {
        DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), NewColor);
    }
}

FVector AMagicalOrbActor::GetActorLocationCustom() const
{
    return GetActorLocation();
}

void AMagicalOrbActor::SetActorLocationCustom(FVector NewLocation)
{
    SetActorLocation(NewLocation);
}