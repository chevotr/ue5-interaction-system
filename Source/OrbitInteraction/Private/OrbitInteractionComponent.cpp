#include "OrbitInteractionComponent.h"

#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "OrbitInteractable.h"

UOrbitInteractionComponent::UOrbitInteractionComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bAllowTickOnDedicatedServer = false;
    PrimaryComponentTick.TickInterval = 0.05f;
}

void UOrbitInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    UpdateFocus(FindTarget());
}

AActor* UOrbitInteractionComponent::FindTarget() const
{
    const APawn* Pawn = Cast<APawn>(GetOwner());
    const APlayerController* Controller = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
    const UWorld* World = GetWorld();
    if (!World || !Controller || !Controller->IsLocalController() || TraceDistance <= 0.f)
    {
        return nullptr;
    }

    FVector Start;
    FRotator Rotation;
    Controller->GetPlayerViewPoint(Start, Rotation);
    const FVector End = Start + Rotation.Vector() * TraceDistance;

    FHitResult Hit;
    const FCollisionQueryParams Query(SCENE_QUERY_STAT(OrbitInteraction), false, Pawn);
    if (!World->LineTraceSingleByChannel(Hit, Start, End, TraceChannel, Query))
    {
        return nullptr;
    }

    AActor* Actor = Hit.GetActor();
    return IsValid(Actor) && Actor->Implements<UOrbitInteractable>() ? Actor : nullptr;
}

void UOrbitInteractionComponent::UpdateFocus(AActor* Target)
{
    const FText Prompt = Target
        ? IOrbitInteractable::Execute_GetInteractionPrompt(Target, GetOwner())
        : FText::GetEmpty();
    if (FocusedActor.Get() == Target && bHadFocus == (Target != nullptr) && FocusedPrompt.EqualTo(Prompt))
    {
        return;
    }

    FocusedActor = Target;
    FocusedPrompt = Prompt;
    bHadFocus = Target != nullptr;
    OnFocusChanged.Broadcast(Target, Prompt);
}

bool UOrbitInteractionComponent::TryInteract()
{
    AActor* Target = FindTarget();
    if (!IsValid(Target))
    {
        return false;
    }

    IOrbitInteractable::Execute_Interact(Target, GetOwner());
    return true;
}
