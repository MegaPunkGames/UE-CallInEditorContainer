#pragma once

#include "CallInEditorContainer.h"

#include "CIEContainerDemoActor.generated.h"

class UObject;

DECLARE_LOG_CATEGORY_EXTERN(LogCIEContainerDemo, Log, All);

UENUM()
enum class ERandomEnum
{
	ValueOne = 0,
	ValueTwo,
	ValueThree,
};

UCLASS()
class ACIEContainerDemoActor : public AActor
{
	GENERATED_BODY()

public:
	ACIEContainerDemoActor();

public:
#if WITH_EDITOR
	virtual bool CanEditChange(const FProperty* InProperty) const override;
#endif

private:
	UPROPERTY(VisibleDefaultsOnly, Category="CIEContainer|SubCategory|Demo")
	FCallInEditorContainer DemoContainer;
	UPROPERTY(VisibleInstanceOnly, Category="CIEContainer|EditCondition", meta=(DisplayAfter="bEditCondition", EditCondition = "!bEditCondition"))
	FCallInEditorContainer EditConditionContainer;
	UPROPERTY(VisibleAnywhere, Category="CIEContainer|EditCondition", meta=(DisplayAfter="EnumProperty", EditCondition = "EnumProperty == ERandomEnum::ValueThree", EditConditionHides))
	FCallInEditorContainer ComplexEditConditionContainer;
	UPROPERTY(VisibleAnywhere, Category="CIEContainer|CanEditChange", meta=(DisplayAfter = "bCanEditChangeCondition"))
	FCallInEditorContainer CanEditChangeContainer;
/*	UPROPERTY(VisibleAnywhere, Category="CIEContainer|CanEditChange", meta=(DisplayAfter = "bCanEditChangeCondition", EditConditionHides))
	FCallInEditorContainer CanEditChangeHidesContainer;*/

	UPROPERTY(EditAnywhere, Category="CIEContainer|EditCondition")
	bool bEditCondition;
	UPROPERTY(EditAnywhere, Category="CIEContainer|EditCondition")
	ERandomEnum EnumProperty;

	UPROPERTY(EditAnywhere, Category="CIEContainer|CanEditChange")
	bool bCanEditChangeCondition;

	UFUNCTION(DisplayName="DisplayName Support", meta=(Tooltip = "Button disabling on EditCondition", CallInEditorContainer="DemoContainer"))
	void TestCallInContainer() const;

	UFUNCTION(meta=(CallInEditorContainer="EditConditionContainer"))
	void TestEditConditionDisabled() const;

	UFUNCTION(meta=(CallInEditorContainer="ComplexEditConditionContainer"))
	void TestComplexEditCondition() const;

	UFUNCTION(meta=(CallInEditorContainer="CanEditChangeContainer"))
	void CanEditChangeAction() const;

	UFUNCTION(meta=(CallInEditorContainer="CanEditChangeHidesContainer"))
	void CanEditChangeHiddenAction() const;

	UFUNCTION(CallInEditor, Category="CIEContainer|BadDefaultBehaviour")
	void BadCallInEditor() const { }
};
