// Copyright 2023-2026 - MegaPunk Games Inc. - All Rights Reserved


#include "CallInEditorContainerDetails.h"

#include "DetailWidgetRow.h"
#include "IDetailChildrenBuilder.h"
#include "IPropertyUtilities.h"
#include "PropertyCustomizationHelpers.h"
#include "Widgets/Layout/SWrapBox.h"
#include "Misc/EngineVersionComparison.h"

#if UE_VERSION_OLDER_THAN(5, 5, 0)
#include "K2Node_CallFunction.h"
#else
#include "ObjectTools.h"
#endif

DEFINE_LOG_CATEGORY(LogCallInEditorContainer);
static const FName CallInEditorMeta(TEXT("CallInEditor"));
static const FName EditConditionMeta(TEXT("EditCondition"));
static const FName EditConditionHidesMeta(TEXT("EditConditionHides"));
static const FName CallInEditorContainerMeta(TEXT("CallInEditorContainer"));

#define LOCTEXT_NAMESPACE "CallInEditorContainerEditor"

TSharedRef<IPropertyTypeCustomization> FCallInEditorContainerDetails::MakeInstance()
{
    return MakeShareable(new FCallInEditorContainerDetails);
}

bool FCallInEditorContainerDetails::IsHiddenInContext(const TSharedRef<IPropertyHandle>& PropertyHandle, TArray<UObject*> OuterObjects)
{
    return OuterObjects.Num() == 1 && OuterObjects[0]->HasAllFlags(RF_ClassDefaultObject) &&
        PropertyHandle->GetProperty()->HasAnyPropertyFlags(CPF_DisableEditOnTemplate);
}

void FCallInEditorContainerDetails::CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    TArray<UObject*> OuterObjects;
    PropertyHandle->GetOuterObjects(OuterObjects);

    // Nothing to show
    if (OuterObjects.Num() == 0)
        return;
    
    // Validate and warn if EditCondition is not supported for button disabling. See https://github.com/MegaPunkGames/UE-CallInEditorContainer/issues/3
    const FString& EditCondition = PropertyHandle->GetMetaData(EditConditionMeta);
    const bool bEditConditionHides = PropertyHandle->GetBoolMetaData(EditConditionHidesMeta);
    FProperty* Property = PropertyHandle->GetProperty();
    bool bNegate;
    const FBoolProperty* EditConditionProperty = PropertyCustomizationHelpers::GetEditConditionProperty(Property, bNegate);

    // Complex EditCondition are unreliable because we have no way of evaluating the expression so warn of bad output
    UE_CLOG(!EditCondition.IsEmpty() && !bEditConditionHides && EditConditionProperty == nullptr, LogCallInEditorContainer, Warning,
            TEXT("Unsupported EditCondition on '%s'. CallInEditorContainer does not support disabling the function button with complex EditCondition expressions. Button will always be enabled, you should use CanEditChange instead. You can also use EditConditionHides to hide it instead."), *PropertyHandle->GetProperty()->GetNameCPP());

    // Customization is requested for InstanceOnly containers, so we need to validate that we are actually visible in the context of a CDO
    if (IsHiddenInContext(PropertyHandle, OuterObjects))
        return;

    // EditConditionHides will only work for header rows, adding our buttons as children will only make them disabled, not hidden. We therefore use the header row
    //  when hiding from an EditCondition and using the custom builder when hiding otherwise (from CanEditChange)
    if (!IsHiddenManually(PropertyHandle))
        return;

    // Add to header
    HeaderRow
    [
        CreateFunctionListWrapBox(PropertyHandle, OuterObjects)
    ];
}

void FCallInEditorContainerDetails::CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    TArray<UObject*> OuterObjects;
    PropertyHandle->GetOuterObjects(OuterObjects);

    // Nothing to show
    if (OuterObjects.Num() == 0)
        return;
    
    // Customization is requested for InstanceOnly containers, so we need to validate that we are actually visible in the context of a CDO
    if (IsHiddenInContext(PropertyHandle, OuterObjects))
        return;

    // EditConditionHides will only work for header rows, adding our buttons as children will only make them disabled, not hidden. We therefore use the header row
    //  when hiding from an EditCondition and using the custom builder when hiding otherwise (from CanEditChange)
    if (IsHiddenManually(PropertyHandle))
        return;

    TSharedRef<FCallInEditorContainerEditConditionTrackerBuilder> WidgetBuilder = MakeShared<FCallInEditorContainerEditConditionTrackerBuilder>(PropertyHandle, OuterObjects, CustomizationUtils.GetPropertyUtilities());
    ChildBuilder.AddCustomBuilder(WidgetBuilder);
}

bool FCallInEditorContainerDetails::IsHiddenManually(const TSharedRef<IPropertyHandle>& PropertyHandle)
{
    const FString& EditCondition = PropertyHandle->GetMetaData(EditConditionMeta);
    const bool bEditConditionHides = PropertyHandle->GetBoolMetaData(EditConditionHidesMeta);

    return !EditCondition.IsEmpty() && bEditConditionHides;
}

bool FCallInEditorContainerDetails::IsSelectionEditable(const TSharedRef<IPropertyHandle>& PropertyHandle, const TArray<UObject*>& OuterObjects)
{
    bool bNegate;
    const bool bHasEditCondition = !PropertyHandle->GetMetaData(EditConditionMeta).IsEmpty();
    const FBoolProperty* EditConditionProperty = PropertyCustomizationHelpers::GetEditConditionProperty(PropertyHandle->GetProperty(), bNegate);

    for (UObject* CurrentOuter : OuterObjects)
    {
        if (!IsValid(CurrentOuter))
            continue;

        bool bEditable = true;

        if (EditConditionProperty)
        {
            const void* ValuePtr = EditConditionProperty->ContainerPtrToValuePtr<uint8>(CurrentOuter);
            if (ValuePtr != nullptr)
            {
                bEditable = EditConditionProperty->GetPropertyValue(ValuePtr);

                if (bNegate)
                    bEditable = !bEditable;
            }
        }
        else if (!bHasEditCondition) // Do not evaluate CanEditChange when there is an EditCondition (complex)
        {
            // We cannot create the property chain (private API), but we can use the FProperty version of CanEditChange
            bEditable = CurrentOuter->CanEditChange(PropertyHandle->GetProperty());
        }

        if (!bEditable)
        {
            return false;
        }
    }

    return true;
}

TSharedRef<SWrapBox> FCallInEditorContainerDetails::CreateFunctionListWrapBox(const TSharedRef<IPropertyHandle>& PropertyHandle, TArray<UObject*> OuterObjects)
{
    const FString ThisPropertyName = PropertyHandle->GetProperty()->GetNameCPP();
    const UClass* CurrentClass = PropertyHandle->GetOuterBaseClass();
    TSharedRef<SWrapBox> ButtonBox = SNew(SWrapBox);

    while(CurrentClass != nullptr && CurrentClass != UObject::StaticClass())
    {
        TArray<FName> FunctionNames;

        CurrentClass->GenerateFunctionList(FunctionNames);
        for (const FName& FunctionName : FunctionNames)
        {
            UFunction* Function = CurrentClass->FindFunctionByName(FunctionName, EIncludeSuperFlag::ExcludeSuper);

            if (Function == nullptr || Function->NumParms > 0 || Function->GetMetaData(CallInEditorContainerMeta) != ThisPropertyName ||
                Function->ReturnValueOffset != MAX_uint16 || Function->HasAnyFunctionFlags(FUNC_Static))
            {
                continue;
            }

            const bool bIsCallInEditor = Function->GetBoolMetaData(CallInEditorMeta);
            if (bIsCallInEditor)
            {
                UE_LOG(LogCallInEditorContainer, Warning, TEXT("CallInEditorContainer function '%s' is marked as CallInEditor. This will lead to a duplicated button in the Details panel. You should remove the CallInEditor attribute."), *FunctionName.ToString());
            }

#if UE_VERSION_OLDER_THAN(5, 5, 0)
            FText ButtonLabel = UK2Node_CallFunction::GetUserFacingFunctionName(Function);
#else
            FText ButtonLabel = ObjectTools::GetUserFacingFunctionName(Function);
#endif
            FText ButtonToolTip = Function->GetToolTipText();
            if (ButtonToolTip.IsEmpty())
            {
                ButtonToolTip = ButtonLabel;
            }

            TSharedRef<SButton> FunctionButton = SNew(SButton)
                .Text(ButtonLabel)
                .ToolTipText(ButtonToolTip)
                .HAlign(HAlign_Center)
                .VAlign(VAlign_Center)
                .OnClicked_Lambda([OuterObjects, Function, bIsCallInEditor]()
                {
                    // We need to make the function CallInEditor to execute it.
                    if (!bIsCallInEditor)
                        Function->SetMetaData(CallInEditorMeta, TEXT("true"));

                    // Call on all selected objects
                    for (UObject* Owner : OuterObjects)
                    {
                        Owner->ProcessEvent(Function, nullptr);
                    }

                    // Reset state
                    if (!bIsCallInEditor)
                        Function->SetMetaData(CallInEditorMeta, TEXT("false"));

                    return FReply::Handled();
                })
                .IsEnabled_Lambda([PropertyHandle, OuterObjects] ()
                {
                    return IsSelectionEditable(PropertyHandle, OuterObjects);
                });

            ButtonBox->AddSlot()
                     .Padding(5.0f, 3.0f)
            [
                FunctionButton
            ];
        }

        CurrentClass = CurrentClass->GetSuperClass();
    }

    return ButtonBox;
}

FCallInEditorContainerEditConditionTrackerBuilder::FCallInEditorContainerEditConditionTrackerBuilder(const TSharedRef<IPropertyHandle>& InPropertyHandle, const TArray<UObject*>& InSelection, const TSharedPtr<IPropertyUtilities>& InPropertyUtils)
    : PropertyHandle(InPropertyHandle), Selection(InSelection), PropertyUtils(InPropertyUtils)
{
    
}

FCallInEditorContainerEditConditionTrackerBuilder::~FCallInEditorContainerEditConditionTrackerBuilder()
{
    
}

void FCallInEditorContainerEditConditionTrackerBuilder::SetOnRebuildChildren(FSimpleDelegate InOnRegenerateChildren)
{
    OnRegenerateChildren = InOnRegenerateChildren;
}

void FCallInEditorContainerEditConditionTrackerBuilder::GenerateHeaderRowContent(FDetailWidgetRow& HeaderRow)
{
}

void FCallInEditorContainerEditConditionTrackerBuilder::GenerateChildContent(IDetailChildrenBuilder& ChildBuilder)
{
    bool bNegate;
    const bool bEditConditionHides = PropertyHandle->GetBoolMetaData(EditConditionHidesMeta);
    const FBoolProperty* EditConditionProperty = PropertyCustomizationHelpers::GetEditConditionProperty(PropertyHandle->GetProperty(), bNegate);
    const bool bCanHide = EditConditionProperty == nullptr && bEditConditionHides;

    bHidden = bCanHide && !FCallInEditorContainerDetails::IsSelectionEditable(PropertyHandle, Selection);
    if (bHidden)
        return;

    ChildBuilder.AddCustomRow(LOCTEXT("", ""))
    [
        FCallInEditorContainerDetails::CreateFunctionListWrapBox(PropertyHandle, Selection)
    ];
}

FName FCallInEditorContainerEditConditionTrackerBuilder::GetName() const
{
    static const FName Name("CallInEditorContainerEditConditionTrackerBuilder");
    return Name;	
}

void FCallInEditorContainerEditConditionTrackerBuilder::Tick(float DeltaTime)
{
    bool bNegate;
    const bool bEditConditionHides = PropertyHandle->GetBoolMetaData(EditConditionHidesMeta);
    const FBoolProperty* EditConditionProperty = PropertyCustomizationHelpers::GetEditConditionProperty(PropertyHandle->GetProperty(), bNegate);
    const bool bCanHide = EditConditionProperty == nullptr && bEditConditionHides;
    const bool bNewHidden = bCanHide && !FCallInEditorContainerDetails::IsSelectionEditable(PropertyHandle, Selection);

    if (bHidden != bNewHidden)
    {
        // Refresh when visibility changes
#if UE_VERSION_OLDER_THAN(5, 4, 0)
        PropertyUtils->ForceRefresh();
#else
        PropertyUtils->RequestForceRefresh();
#endif
    }

    IDetailCustomNodeBuilder::Tick(DeltaTime);
}

#undef LOCTEXT_NAMESPACE
