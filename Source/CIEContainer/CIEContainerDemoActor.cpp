// Copyright 2023-2026 - MegaPunk Games Inc. - All Rights Reserved

#include "CIEContainerDemoActor.h"


DEFINE_LOG_CATEGORY(LogCIEContainerDemo);

ACIEContainerDemoActor::ACIEContainerDemoActor()
{
    PrimaryActorTick.bCanEverTick = false;
}

#if WITH_EDITOR
bool ACIEContainerDemoActor::CanEditChange(const FProperty* InProperty) const
{
    if (InProperty->GetName() == GET_MEMBER_NAME_CHECKED(ACIEContainerDemoActor, CanEditChangeContainer) ||
        InProperty->GetName() == GET_MEMBER_NAME_CHECKED(ACIEContainerDemoActor, CanEditChangeHidesContainer))
    {
        return bCanEditChangeCondition;
    }
    
    return Super::CanEditChange(InProperty) || true;
}
#endif

void ACIEContainerDemoActor::TestCallInContainer() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("TestCallInContainer called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::TestEditConditionDisabled() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("TestEditConditionDisabled called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::TestComplexEditCondition() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("TestComplexEditCondition called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::TestComplexEditConditionHides() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("TestComplexEditConditionHides called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::CanEditChangeAction() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("CanEditChangeAction called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::CanEditChangeHiddenAction() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("CanEditChangeHiddenAction called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::TestVisibleAnywhere() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("TestVisibleAnywhere called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::TestVisibleInstance() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("TestVisibleInstance called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::TestVisibleDefaults() const
{
    UE_LOG(LogCIEContainerDemo, Log, TEXT("TestVisibleDefaults called on actor %s"), *this->GetActorNameOrLabel());
}
