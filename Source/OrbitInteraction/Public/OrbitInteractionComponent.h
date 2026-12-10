#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "OrbitInteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOrbitFocusChanged, AActor*, Target, FText, Prompt);

UCLASS(ClassGroup = (Orbit), meta = (BlueprintSpawnableComponent))
class ORBITINTERACTION_API UOrbitInteractionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOrbitInteractionComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Interaction", meta = (ClampMin = "0.0", Units = "cm"))
    float TraceDistance = 350.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Interaction")
    TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

    UPROPERTY(BlueprintAssignable, Category = "Orbit Interaction")
    FOrbitFocusChanged OnFocusChanged;

    UFUNCTION(BlueprintCallable, Category = "Orbit Interaction")
    bool TryInteract();

protected:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction) override;

private:
    AActor* FindTarget() const;
    void UpdateFocus(AActor* Target);

    TWeakObjectPtr<AActor> FocusedActor;
    FText FocusedPrompt;
    bool bHadFocus = false;
};
