// Copyright 2026 - MegaPunk Games Inc. - All Rights Reserved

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
#if WITH_EDITORONLY_DATA
    // Basic tests
    UPROPERTY(VisibleAnywhere, Category="CIEContainer|SubCategory")
    FCallInEditorContainer MainContainer;
    UPROPERTY(VisibleAnywhere, Category="CIEContainer|Dynamic|EditCondition", meta=(DisplayAfter="bEditCondition", EditCondition = "bEditCondition"))
    FCallInEditorContainer EditConditionContainer;
    UPROPERTY(VisibleAnywhere, Category="CIEContainer|Dynamic|EditCondition", meta=(DisplayAfter="EnumConditionProperty", EditCondition = "EnumConditionProperty == ERandomEnum::ValueThree"))
    FCallInEditorContainer ComplexEditConditionContainer;
    UPROPERTY(VisibleAnywhere, Category="CIEContainer|Dynamic|EditCondition", meta=(DisplayAfter="EnumConditionProperty", EditCondition = "EnumConditionProperty == ERandomEnum::ValueThree", EditConditionHides))
    FCallInEditorContainer ComplexEditConditionHidesContainer;
    UPROPERTY(VisibleAnywhere, Category="CIEContainer|Dynamic|CanEditChange", meta=(DisplayAfter = "bCanEditChangeCondition"))
    FCallInEditorContainer CanEditChangeContainer;
    UPROPERTY(VisibleAnywhere, Category="CIEContainer|Dynamic|CanEditChange", meta=(DisplayAfter = "bCanEditChangeCondition", EditConditionHides))
    FCallInEditorContainer CanEditChangeHidesContainer;

    // Visibility tests
    UPROPERTY(VisibleAnywhere, Category="CIEContainer|Visibility")
    FCallInEditorContainer VisibleContainer;
    UPROPERTY(VisibleDefaultsOnly, Category="CIEContainer|Visibility")
    FCallInEditorContainer DefaultsContainer;
    UPROPERTY(VisibleInstanceOnly, Category="CIEContainer|Visibility")
    FCallInEditorContainer InstanceContainer;
#endif

    UPROPERTY(EditAnywhere, Category="CIEContainer|Dynamic|EditCondition")
    bool bEditCondition;
    UPROPERTY(EditAnywhere, Category="CIEContainer|Dynamic|EditCondition")
    ERandomEnum EnumConditionProperty;

    UPROPERTY(EditAnywhere, Category="CIEContainer|Dynamic|CanEditChange")
    bool bCanEditChangeCondition;

    UFUNCTION(DisplayName="DisplayName Support", meta=(Tooltip = "Button tooltip", CallInEditorContainer="MainContainer"))
    void TestCallInContainer() const;

    UFUNCTION(meta=(CallInEditorContainer="EditConditionContainer"))
    void TestEditConditionDisabled() const;

    UFUNCTION(meta=(CallInEditorContainer="ComplexEditConditionContainer"))
    void TestComplexEditCondition() const;

    UFUNCTION(meta=(CallInEditorContainer="ComplexEditConditionHidesContainer"))
    void TestComplexEditConditionHides() const;

    UFUNCTION(meta=(CallInEditorContainer="CanEditChangeContainer"))
    void CanEditChangeAction() const;

    UFUNCTION(meta=(CallInEditorContainer="CanEditChangeHidesContainer"))
    void CanEditChangeHiddenAction() const;

    UFUNCTION(meta=(CallInEditorContainer="VisibleContainer"))
    void TestVisibleAnywhere() const;

    UFUNCTION(meta=(CallInEditorContainer="InstanceContainer"))
    void TestVisibleInstance() const;

    UFUNCTION(meta=(CallInEditorContainer="DefaultsContainer"))
    void TestVisibleDefaults() const;

    // This UFUNCTION demonstrates the original details placement bug for nested category functions.
    UFUNCTION(CallInEditor, Category="CIEContainer|BadDefaultBehaviour")
    void BadCallInEditor() const { }
};
