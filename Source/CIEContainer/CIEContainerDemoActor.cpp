


#include "CIEContainerDemoActor.h"


DEFINE_LOG_CATEGORY(LogCIEContainerDemo);

ACIEContainerDemoActor::ACIEContainerDemoActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

#if WITH_EDITOR
bool ACIEContainerDemoActor::CanEditChange(const FProperty* InProperty) const
{
	if (InProperty->GetName() == GET_MEMBER_NAME_CHECKED(ACIEContainerDemoActor, CanEditChangeContainer)/* ||
		InProperty->GetName() == GET_MEMBER_NAME_CHECKED(ACIEContainerDemoActor, CanEditChangeHidesContainer)*/)
	{
		return bCanEditChangeCondition;
	}

	return Super::CanEditChange(InProperty);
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
	UE_LOG(LogCIEContainerDemo, Log, TEXT("TestCallInContainer2 called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::CanEditChangeAction() const
{
	UE_LOG(LogCIEContainerDemo, Log, TEXT("CanEditChangeAction called on actor %s"), *this->GetActorNameOrLabel());
}

void ACIEContainerDemoActor::CanEditChangeHiddenAction() const
{
	UE_LOG(LogCIEContainerDemo, Log, TEXT("CanEditChangeHiddenAction called on actor %s"), *this->GetActorNameOrLabel());
}

