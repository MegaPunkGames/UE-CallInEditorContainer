// Copyright 2026 - MegaPunk Games Inc. - All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "IDetailCustomNodeBuilder.h"
#include "Widgets/Layout/SWrapBox.h"

DECLARE_LOG_CATEGORY_EXTERN(LogCallInEditorContainer, Log, All);


/**
 * 
 */
class  FCallInEditorContainerDetails : public IPropertyTypeCustomization
{
public:
    static TSharedRef<IPropertyTypeCustomization> MakeInstance();

    virtual void CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils) override;
    virtual void CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils) override;
    
private:
    static bool IsHiddenInContext(const TSharedRef<IPropertyHandle>& PropertyHandle, TArray<UObject*> OuterObjects);
    static bool IsHiddenManually(const TSharedRef<IPropertyHandle>& PropertyHandle);
    static bool IsSelectionEditable(const TSharedRef<IPropertyHandle>& PropertyHandle, const TArray<UObject*>& OuterObjects);

    static TSharedRef<SWrapBox> CreateFunctionListWrapBox(const TSharedRef<IPropertyHandle>& PropertyHandle, TArray<UObject*> OuterObjects);

    friend class FCallInEditorContainerEditConditionTrackerBuilder;
};

class FCallInEditorContainerEditConditionTrackerBuilder : public IDetailCustomNodeBuilder, public FSelfRegisteringEditorUndoClient, public TSharedFromThis<FCallInEditorContainerEditConditionTrackerBuilder>
{
public:
    FCallInEditorContainerEditConditionTrackerBuilder(const TSharedRef<IPropertyHandle>& InPropertyHandle, const TArray<UObject*>& InSelection, const TSharedPtr<IPropertyUtilities>& InPropertyUtils);
    virtual ~FCallInEditorContainerEditConditionTrackerBuilder() override;

    virtual void SetOnRebuildChildren(FSimpleDelegate InOnRegenerateChildren) override;
    virtual void GenerateHeaderRowContent(FDetailWidgetRow& NodeRow) override;
    virtual void GenerateChildContent(IDetailChildrenBuilder& ChildrenBuilder) override;
    virtual bool InitiallyCollapsed() const override { return false; }
    virtual FName GetName() const override;
    virtual TSharedPtr<IPropertyHandle> GetPropertyHandle() const override { return PropertyHandle; }
    virtual void Tick(float DeltaTime) override;
    virtual bool RequiresTick() const override { return true; }
private:
    TSharedRef<IPropertyHandle> PropertyHandle;
    TArray<UObject*> Selection;
    TSharedPtr<IPropertyUtilities> PropertyUtils;

    FSimpleDelegate OnRegenerateChildren;
    bool bHidden = false;
};
