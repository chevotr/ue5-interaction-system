#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "OrbitInteractable.generated.h"

class AActor;

UINTERFACE(BlueprintType, Blueprintable)
class ORBITINTERACTION_API UOrbitInteractable : public UInterface
{
    GENERATED_BODY()
};

class ORBITINTERACTION_API IOrbitInteractable
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Orbit Interaction")
    FText GetInteractionPrompt(AActor* Interactor) const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Orbit Interaction")
    void Interact(AActor* Interactor);
};
