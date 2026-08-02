// Copyright 2025-2026 - MegaPunk Games Inc. - All Rights Reserved


#include "CallInEditorContainerBPDetails.h"

#include "BlueprintEditorModule.h"
#include "CIECConstants.h"
#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "IDetailGroup.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Widgets/Input/SNumericEntryBox.h"

TSharedPtr<IDetailCustomization> FCallInEditorContainerBPDetails::MakeInstance(TSharedPtr<IBlueprintEditor> BlueprintEditor)
{
    const TArray<UObject*>* Objects = BlueprintEditor.IsValid() ? BlueprintEditor->GetObjectsCurrentlyBeingEdited() : nullptr;
    if (Objects != nullptr && Objects->Num() == 1)
    {
        if (UBlueprint* Blueprint = Cast<UBlueprint>((*Objects)[0]))
        {
            return MakeShared<FCallInEditorContainerBPDetails>(MakeWeakObjectPtr(Blueprint));
        }
    }

    return nullptr;
}

void FCallInEditorContainerBPDetails::PendingDelete()
{
    WeakBlueprint = nullptr;
    DetailBuilder = nullptr;
}

void FCallInEditorContainerBPDetails::CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder)
{
    DetailBuilder = &InDetailBuilder;
    
    FProperty* VariableProperty = GetVariableProperty();
    if (VariableProperty == nullptr)
        return;

    // CIE Container section
    IDetailCategoryBuilder& CIECCategory = InDetailBuilder.EditCategory("CallInEditorContainer");
    int32 MetadataSortOrder = DetailBuilder->EditCategory("Variable").GetSortOrder();
    CIECCategory.SetSortOrder(++MetadataSortOrder);
    DetailBuilder->EditCategory("DefaultValue").SetSortOrder(++MetadataSortOrder);

    // Visibility
    IDetailGroup& VisibilityGroup = CIECCategory.AddGroup("Visibility", INVTEXT("Container Visibility"), false, true);
    VisibilityGroup.AddWidgetRow()
        .NameContent()
        [
            SNew(STextBlock)
                .Font(IDetailLayoutBuilder::GetDetailFont())
                .Text(FText::FromString(TEXT("Show in Defaults")))
                .ToolTipText(FText::FromString(TEXT("Display the container in the class defaults properties.")))
        ]
        .ValueContent()
        [
            SNew(SCheckBox)
                .IsChecked(VariableProperty->HasAnyPropertyFlags(CPF_DisableEditOnTemplate) ? ECheckBoxState::Unchecked : ECheckBoxState::Checked)
                .OnCheckStateChanged_Lambda([this] (const ECheckBoxState& Value)
                    {
                        FBPVariableDescription* VariableDescription = nullptr;
                        FProperty* VariableProperty = GetVariableProperty(VariableDescription);
                        if (VariableProperty == nullptr || VariableDescription == nullptr)
                            return;
                    
                        SetVisibilityFlag(VariableProperty, VariableDescription, CPF_DisableEditOnTemplate, Value == ECheckBoxState::Checked, TEXT("Set Show on Defaults"));
                    })
        ];
    VisibilityGroup.AddWidgetRow()
        .NameContent()
        [
            SNew(STextBlock)
                .Font(IDetailLayoutBuilder::GetDetailFont())
                .Text(FText::FromString(TEXT("Show on Instances")))
                .ToolTipText(FText::FromString(TEXT("Display the container on placed level instances.")))
        ]
        .ValueContent()
        [
            SNew(SCheckBox)
                .IsChecked(VariableProperty->HasAnyPropertyFlags(CPF_DisableEditOnInstance) ? ECheckBoxState::Unchecked : ECheckBoxState::Checked)
                .OnCheckStateChanged_Lambda([this] (const ECheckBoxState& Value)
                    {                        
                        FBPVariableDescription* VariableDescription = nullptr;
                        FProperty* VariableProperty = GetVariableProperty(VariableDescription);
                        if (VariableProperty == nullptr || VariableDescription == nullptr)
                            return;

                        SetVisibilityFlag(VariableProperty, VariableDescription, CPF_DisableEditOnInstance, Value == ECheckBoxState::Checked, TEXT("Set Show on Instances"));
                    })
        ];

    // Display After
    CIECCategory.AddCustomRow(FText::FromString(TEXT("Display After")))
        .NameContent()
        [
            SNew(STextBlock)
                .Font(IDetailLayoutBuilder::GetDetailFont())
                .Text(FText::FromString(TEXT("Display After")))
                .ToolTipText(FText::FromString(TEXT("Display the container after the provided property.")))
        ]
        .ValueContent()
        [
            SNew(SEditableTextBox)
                .Text(FText::FromString(VariableProperty->GetMetaData(DisplayAfterMeta)))
                .OnTextCommitted_Lambda([this] (const FText& Value, ETextCommit::Type CommitType)
                    {
                        FBPVariableDescription* VariableDescription = nullptr;
                        FProperty* VariableProperty = GetVariableProperty(VariableDescription);
                        if (VariableProperty == nullptr || VariableDescription == nullptr)
                            return;

                        FString NewValue = Value.ToString();
                        if (NewValue != VariableProperty->GetMetaData(DisplayAfterMeta) && CommitType != ETextCommit::OnCleared)
                        {
                            FScopedTransaction Transaction(FText::FromString(TEXT("Set Display After")));
                            WeakBlueprint->Modify();

                            if (Value.IsEmpty())
                            {
                                VariableDescription->RemoveMetaData(DisplayAfterMeta);
                                VariableProperty->RemoveMetaData(DisplayAfterMeta);
                            }
                            else
                            {
                                VariableDescription->SetMetaData(DisplayAfterMeta, *NewValue);
                                VariableProperty->SetMetaData(DisplayAfterMeta, *NewValue);
                            }
                            
                            MarkBlueprintModifiedAndRefresh();
                        }
                    })
                .RevertTextOnEscape(true)
        ];

    // Display Priority
    CIECCategory.AddCustomRow(FText::FromString(TEXT("Display Priority")))
        .NameContent()
        [
            SNew(STextBlock)
                .Font(IDetailLayoutBuilder::GetDetailFont())
                .Text(FText::FromString(TEXT("Display Priority")))
                .ToolTipText(FText::FromString(TEXT("Display priority of the container.")))
        ]
        .ValueContent()
        [
            // SNumericEntryBox doesn't show a background unless it has a value, so display a non-interactive one
            SNew(SOverlay)
                +SOverlay::Slot()
                    .HAlign(HAlign_Fill)
                    .VAlign(VAlign_Fill)
                [
                    SNew(SEditableTextBox)
                        .Font(IDetailLayoutBuilder::GetDetailFont())
                        .Visibility(EVisibility::HitTestInvisible)
                ]
                +SOverlay::Slot()
                    .HAlign(HAlign_Fill)
                    .VAlign(VAlign_Fill)
                [
                    SNew(SNumericEntryBox<int32>)
                        .Font(IDetailLayoutBuilder::GetDetailFont())
                        .AllowSpin(true)
                        .MinValue(0)
                        .MinSliderValue(0)
                        .UndeterminedString(INVTEXT("-"))
                        .Value(VariableProperty->HasMetaData(DisplayPriorityMeta) ? VariableProperty->GetIntMetaData(DisplayPriorityMeta) : TOptional<int32>{})
                        .OnValueCommitted_Lambda([this] (int32 Value, ETextCommit::Type CommitType)
                            {
                                FBPVariableDescription* VariableDescription = nullptr;
                                FProperty* VariableProperty = GetVariableProperty(VariableDescription);
                                if (VariableProperty == nullptr || VariableDescription == nullptr)
                                    return;

                                FString NewValue = FString::FromInt(Value);
                                if (NewValue != VariableProperty->GetMetaData(DisplayPriorityMeta) && CommitType != ETextCommit::OnCleared)
                                {
                                    FScopedTransaction Transaction(FText::FromString(TEXT("Set Display Priority")));
                                    WeakBlueprint->Modify();

                                    VariableDescription->SetMetaData(DisplayPriorityMeta, *NewValue);
                                    VariableProperty->SetMetaData(DisplayPriorityMeta, *NewValue);
                                    
                                    MarkBlueprintModifiedAndRefresh();
                                }
                            })
                ]
        ]
        .ExtensionContent()
        [
            SNew(SButton)
                .IsFocusable(false)
                .ToolTipText(INVTEXT("Remove display priority"))
                .ButtonStyle(FAppStyle::Get(), "SimpleButton")
                .ForegroundColor(FSlateColor(FColor::Red))
                .ContentPadding(0)
                .Visibility(VariableProperty->HasMetaData(DisplayPriorityMeta) ? EVisibility::Visible : EVisibility::Hidden)
                .OnClicked_Lambda([this] ()
                    {
                        FBPVariableDescription* VariableDescription = nullptr;
                        FProperty* VariableProperty = GetVariableProperty(VariableDescription);
                        if (VariableProperty == nullptr || VariableDescription == nullptr)
                            return FReply::Unhandled();
                                                
                        FScopedTransaction Transaction(FText::FromString(TEXT("Remove display priority")));
                        WeakBlueprint->Modify();

                        VariableDescription->RemoveMetaData(DisplayPriorityMeta);
                        VariableProperty->RemoveMetaData(DisplayPriorityMeta);
                        
                        MarkBlueprintModifiedAndRefresh();

                        return FReply::Handled();
                    })
                .Content()
                [
                    SNew(SImage)
                        .Image(FAppStyle::GetBrush("Icons.Delete"))
                        .ColorAndOpacity(FSlateColor::UseForeground())
                ]
        ];

    // Edit Condition
    CIECCategory.AddCustomRow(FText::FromString(TEXT("Edit Condition")))
        .NameContent()
        [
            SNew(STextBlock)
                .Font(IDetailLayoutBuilder::GetDetailFont())
                .Text(FText::FromString(TEXT("Edit Condition")))
                .ToolTipText(FText::FromString(TEXT("Edit condition of the container.")))
        ]
        .ValueContent()
        [
            SNew(SEditableTextBox)
                .Text(FText::FromString(VariableProperty->GetMetaData(EditConditionMeta)))
                .OnTextCommitted_Lambda([this] (const FText& Value, ETextCommit::Type CommitType)
                    {
                        FBPVariableDescription* VariableDescription = nullptr;
                        FProperty* VariableProperty = GetVariableProperty(VariableDescription);
                        if (VariableProperty == nullptr || VariableDescription == nullptr)
                            return;

                        FString NewValue = Value.ToString();
                        if (NewValue != VariableProperty->GetMetaData(EditConditionMeta) && CommitType != ETextCommit::OnCleared)
                        {
                            FScopedTransaction Transaction(FText::FromString(TEXT("Set Edit Condition")));
                            WeakBlueprint->Modify();

                            if (Value.IsEmpty())
                            {
                                VariableDescription->RemoveMetaData(EditConditionMeta);
                                VariableProperty->RemoveMetaData(EditConditionMeta);
                            }
                            else
                            {
                                VariableDescription->SetMetaData(EditConditionMeta, *NewValue);
                                VariableProperty->SetMetaData(EditConditionMeta, *NewValue);
                            }
                            
                            MarkBlueprintModifiedAndRefresh();
                        }
                    })
                .RevertTextOnEscape(true)
        ];

    // Edit Condition Hides
    CIECCategory.AddCustomRow(FText::FromString(TEXT("Edit Condition Hides")))
        .NameContent()
        [
            SNew(STextBlock)
                .Font(IDetailLayoutBuilder::GetDetailFont())
                .Text(FText::FromString(TEXT("Edit Condition Hides")))
                .ToolTipText(FText::FromString(TEXT("Edit condition of the container.")))
        ]
        .ValueContent()
        [
            SNew(SCheckBox)
                .IsEnabled(VariableProperty->HasMetaData(EditConditionMeta) && !VariableProperty->GetMetaData(EditConditionMeta).IsEmpty())
                .IsChecked(VariableProperty->HasMetaData(EditConditionHidesMeta) ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
                .OnCheckStateChanged_Lambda([this] (const ECheckBoxState& Value)
                    {
                        FBPVariableDescription* VariableDescription = nullptr;
                        FProperty* VariableProperty = GetVariableProperty(VariableDescription);
                        if (VariableProperty == nullptr || VariableDescription == nullptr)
                            return;
                        
                        FScopedTransaction Transaction(FText::FromString(TEXT("Set Edit Condition Hides")));
                        WeakBlueprint->Modify();

                        if (Value == ECheckBoxState::Checked)
                        {
                            VariableDescription->SetMetaData(EditConditionHidesMeta, TEXT(""));
                            VariableProperty->SetMetaData(EditConditionHidesMeta, TEXT(""));
                        }
                        else
                        {
                            VariableDescription->RemoveMetaData(EditConditionHidesMeta);
                            VariableProperty->RemoveMetaData(EditConditionHidesMeta);
                        }
                        
                        MarkBlueprintModifiedAndRefresh();
                    })
        ];
}

FProperty* FCallInEditorContainerBPDetails::GetVariableProperty(FBPVariableDescription*& OutVariableDescription) const
{
    OutVariableDescription = nullptr;

    if (DetailBuilder == nullptr || !WeakBlueprint.IsValid())
        return nullptr;

    TArray<TWeakObjectPtr<UPropertyWrapper>> EditedVariables = DetailBuilder->GetObjectsOfTypeBeingCustomized<UPropertyWrapper>();
    if (EditedVariables.Num() != 1)
        return nullptr;

    if (EditedVariables[0].Get() == nullptr)
        return nullptr;

    FProperty* ResultProperty = EditedVariables[0]->GetProperty();
    for (FBPVariableDescription& VariableDescription : WeakBlueprint->NewVariables)
    {
        if (VariableDescription.VarName == ResultProperty->GetFName())
        {
            OutVariableDescription = &VariableDescription;
        }
    }

    return ResultProperty;
}

void FCallInEditorContainerBPDetails::SetVisibilityFlag(FProperty* Property, FBPVariableDescription* VariableDescription, EPropertyFlags PropertyFlags, bool bSetFlag, const wchar_t* TransactionDescription)
{
        FScopedTransaction Transaction(FText::FromString(TransactionDescription));
        WeakBlueprint->Modify();

        if (bSetFlag)
        {
            // Flags are "inverted" (CPF_DisableEditOnTemplate & CPF_DisableEditOnInstance) so clear to set
            Property->ClearPropertyFlags(PropertyFlags);
        }
        else
        {
            Property->SetPropertyFlags(PropertyFlags);
        }
    
        VariableDescription->PropertyFlags = Property->GetPropertyFlags();
        MarkBlueprintModifiedAndRefresh();
}

void FCallInEditorContainerBPDetails::MarkBlueprintModifiedAndRefresh()
{
    FBlueprintEditorUtils::MarkBlueprintAsModified(WeakBlueprint.Get());

    DetailBuilder->ForceRefreshDetails();
    DetailBuilder = nullptr;
}
