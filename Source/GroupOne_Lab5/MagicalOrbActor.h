/*
** File              : MagicalOrbActor.h
** Course            : COMP217 - C++ Game Development
** Assignment        : Lab #5
** Description       : Magical rotating orb Actor that rotates, pulses light intensity,
**                     cycles mesh color at runtime, and exposes controls to Blueprints.
*/

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

#include "MagicalOrbActor.generated.h"


UCLASS()
class GROUPONE_LAB5_API AMagicalOrbActor : public AActor
{
    GENERATED_BODY()

public:
    AMagicalOrbActor();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // ----------------------------
    // Components
    // ----------------------------
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* Root;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* OrbMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UPointLightComponent* OrbLight;

    // ----------------------------
    // Orb Properties
    // ----------------------------
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orb Properties")
    FRotator RotationRate;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orb Properties")
    float PulseSpeed;

    // Dynamic material for runtime color changes
    UPROPERTY(Transient)
    UMaterialInstanceDynamic* DynamicMaterial;

    // ----------------------------
    // Blueprint-callable functions
    // ----------------------------
    UFUNCTION(BlueprintCallable, Category = "Orb Functions")
    void ToggleLight(bool bEnable);

    UFUNCTION(BlueprintCallable, Category = "Orb Functions")
    void SetRotationRate(FRotator NewRate);

    UFUNCTION(BlueprintCallable, Category = "Orb Functions")
    void SetOrbColor(FLinearColor NewColor);

    UFUNCTION(BlueprintCallable, Category = "Orb Functions")
    FVector GetActorLocationCustom() const;

    UFUNCTION(BlueprintCallable, Category = "Orb Functions")
    void SetActorLocationCustom(FVector NewLocation);
};
