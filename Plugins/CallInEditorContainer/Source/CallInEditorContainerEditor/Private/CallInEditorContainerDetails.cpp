// Copyright 2023-2026 - MegaPunk Games Inc. - All Rights Reserved


#include "CallInEditorContainerDetails.h"

#include "DetailWidgetRow.h"
#include "PropertyCustomizationHelpers.h"
#include "Widgets/Layout/SWrapBox.h"

#if ENGINE_MAJOR_VERSION > 5 || (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 5)
#include "ObjectTools.h"
#else
#include "K2Node_CallFunction.h"
#endif

DEFINE_LOG_CATEGORY(LogCallInEditorContainer);
static const FName CallInEditorMeta(TEXT("CallInEditor"));
static const FName EditConditionMeta(TEXT("EditCondition"));
static const FName EditConditionHidesMeta(TEXT("EditConditionHides"));

TSharedRef<IPropertyTypeCustomization> FCallInEditorContainerDetails::MakeInstance()
{
    return MakeShareable(new FCallInEditorContainerDetails);
}

void FCallInEditorContainerDetails::CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    TArray<UObject*> OuterObjects;
    PropertyHandle->GetOuterObjects(OuterObjects);

    if (OuterObjects.Num() == 0)
        return;

    const FString ThisPropertyName = PropertyHandle->GetProperty()->GetNameCPP();
    const UClass* CurrentClass = PropertyHandle->GetOuterBaseClass();
    
    // Validate and warn if EditCondition is not supported for button disabling. See https://github.com/MegaPunkGames/UE-CallInEditorContainer/issues/3
    bool bNegate;
    const FString& EditCondition = PropertyHandle->GetMetaData(EditConditionMeta);
    const bool bEditConditionHides = PropertyHandle->GetBoolMetaData(EditConditionHidesMeta);
    const FBoolProperty* EditConditionProperty = PropertyCustomizationHelpers::GetEditConditionProperty(PropertyHandle->GetProperty(), bNegate);

    // We can hide if we used CanEditChange to determine editability whereas a complex EditCondition are unreliable
    // TODO: Disabled as it leaves an empty row and we haven't found a way to hook up the view refresh when it's not visible.
    const bool bCanHide = false; //EditConditionProperty == nullptr && bEditConditionHides;

    // Complex EditCondition are unreliable because we have no way of evaluating the expression so warn of bad output
    UE_CLOG(!bCanHide && !EditCondition.IsEmpty() && !bEditConditionHides && EditConditionProperty == nullptr, LogCallInEditorContainer, Warning,
            TEXT("Unsupported EditCondition on '%s'. CallInEditorContainer does not support disabling the function button with complex EditCondition expressions. Button will always be enabled, you should use CanEditChange instead. You can also use EditConditionHides to hide it instead."), *PropertyHandle->GetProperty()->GetNameCPP());

    TSharedRef<SWrapBox> ButtonBox = SNew(SWrapBox).PreferredSize(0);
    while(CurrentClass != nullptr && CurrentClass != UObject::StaticClass())
    {
        TArray<FName> FunctionNames;

        CurrentClass->GenerateFunctionList(FunctionNames);
        for (const FName& FunctionName : FunctionNames)
        {
            UFunction* Function = CurrentClass->FindFunctionByName(FunctionName, EIncludeSuperFlag::ExcludeSuper);

            if (Function == nullptr || Function->NumParms > 0 || Function->GetMetaData(TEXT("CallInEditorContainer")) != ThisPropertyName ||
                Function->ReturnValueOffset != MAX_uint16 || Function->HasAnyFunctionFlags(FUNC_Static))
            {
                continue;
            }

            const bool bIsCallInEditor = Function->GetBoolMetaData(CallInEditorMeta);
            if (bIsCallInEditor)
            {
                UE_LOG(LogCallInEditorContainer, Warning, TEXT("CallInEditorContainer function '%s' is marked as CallInEditor. This will lead to a duplicated button in the Details panel. You should remove the CallInEditor attribute."), *FunctionName.ToString());
            }

    #if ENGINE_MAJOR_VERSION > 5 || (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION >= 5)
            FText ButtonLabel = ObjectTools::GetUserFacingFunctionName(Function);
    #else
            FText ButtonLabel = UK2Node_CallFunction::GetUserFacingFunctionName(Function);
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
                });
            
            if (bCanHide)
            {
                FunctionButton->SetVisibility(TAttribute<EVisibility>::CreateLambda([PropertyHandle, OuterObjects] ()
                    {
                        return IsSelectionEditable(PropertyHandle, OuterObjects) ? EVisibility::Visible : EVisibility::Collapsed;
                    }));
            }
            else
            {
                FunctionButton->SetEnabled(TAttribute<bool>::CreateLambda([PropertyHandle, OuterObjects] ()
                    {
                        return IsSelectionEditable(PropertyHandle, OuterObjects);
                    }));
            }

            ButtonBox->AddSlot()
                .Padding(5.0f, 3.0f)
                [
                    FunctionButton
                ];
        }

        CurrentClass = CurrentClass->GetSuperClass();
    }

    // Add to header
    HeaderRow
    [
        ButtonBox
    ];
}

void FCallInEditorContainerDetails::CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
}

bool FCallInEditorContainerDetails::IsSelectionEditable(TSharedRef<IPropertyHandle> PropertyHandle, const TArray<UObject*>& OuterObjects)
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
        else if (!bHasEditCondition) // Do not evaluate CanEditChange when there is an EditCondition because it could be a complex expression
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
