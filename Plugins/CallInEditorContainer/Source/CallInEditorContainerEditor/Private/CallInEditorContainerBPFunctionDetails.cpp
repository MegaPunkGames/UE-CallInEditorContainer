// Copyright 2025-2026 - MegaPunk Games Inc. - All Rights Reserved


#include "CallInEditorContainerBPFunctionDetails.h"

#include "BlueprintEditorModule.h"
#include "CallInEditorContainer.h"
#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "K2Node_FunctionEntry.h"
#include "CIECConstants.h"
#include "HAL/PlatformApplicationMisc.h"
#include "Kismet2/BlueprintEditorUtils.h"

TSharedPtr<IDetailCustomization> FCallInEditorContainerBPFunctionDetails::MakeInstance(TSharedPtr<IBlueprintEditor> BlueprintEditor)
{
    const TArray<UObject*>* Objects = (BlueprintEditor.IsValid() ? BlueprintEditor->GetObjectsCurrentlyBeingEdited() : nullptr);
    if (Objects != nullptr && Objects->Num() == 1)
    {
        if (UBlueprint* Blueprint = Cast<UBlueprint>((*Objects)[0]))
        {
            return MakeShared<FCallInEditorContainerBPFunctionDetails>(BlueprintEditor, MakeWeakObjectPtr(Blueprint));
        }
    }

    return nullptr;
}

void FCallInEditorContainerBPFunctionDetails::CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder)
{
    DetailBuilder = &InDetailBuilder;
    
    UK2Node_FunctionEntry* FunctionNode = GetFunctionNode();
    if (FunctionNode == nullptr)
        return;
    
    FKismetUserDeclaredFunctionMetadata& FunctionMetadata = FunctionNode->MetaData;
    FString CurrentContainerName;
    if (FunctionMetadata.HasMetaData(CallInEditorContainerMeta))
    {
        CurrentContainerName = FunctionMetadata.GetMetaData(CallInEditorContainerMeta);
    }

    TSharedPtr<FContainerListItem> Selection = BuildContainerNamesList(CurrentContainerName);
    auto GetItemWidget = [] (TSharedPtr<FContainerListItem> ContainerListItem)
    {
        return SNew(STextBlock)
            .Text(FText::FromString(ContainerListItem->ContainerName))
            .ColorAndOpacity(ContainerListItem->GetRenderColor());
    };

    // CIE Container section & metadata widget
    IDetailCategoryBuilder& CIECCategory = InDetailBuilder.EditCategory("CallInEditorContainer");
    int32 MetadataSortOrder = DetailBuilder->EditCategory("Graph").GetSortOrder();
    CIECCategory.SetSortOrder(++MetadataSortOrder);
    DetailBuilder->EditCategory("Inputs").SetSortOrder(++MetadataSortOrder);
    DetailBuilder->EditCategory("Outputs").SetSortOrder(++MetadataSortOrder);

    CIECCategory.AddCustomRow(INVTEXT("CallInEditorContainer"))
        .CopyAction(FUIAction(FExecuteAction::CreateLambda([this] ()
            {
                UK2Node_FunctionEntry* FunctionNode = GetFunctionNode();
                if (FunctionNode == nullptr)
                    return;

                FString Value = FunctionNode->MetaData.GetMetaData(CallInEditorContainerMeta);
                FPlatformApplicationMisc::ClipboardCopy(*Value);
            })))
        .PasteAction(FUIAction(FExecuteAction::CreateLambda([this] ()
            {
                UK2Node_FunctionEntry* FunctionNode = GetFunctionNode();
                if (FunctionNode == nullptr)
                    return;

                FString Value;
                FPlatformApplicationMisc::ClipboardPaste(Value);
                SetContainerValue(FunctionNode, Value);
            })))
        .NameContent()
        [
            SNew(STextBlock)
                .Font(IDetailLayoutBuilder::GetDetailFont())
                .Text(INVTEXT("Function Container"))
                .ToolTipText(INVTEXT("Container within which to put this function's button."))
        ]
        .ValueContent()
        [
            SNew(SHorizontalBox)
            +SHorizontalBox::Slot()
                .FillWidth(1.0)
                [
                    SNew(SComboBox<TSharedPtr<FContainerListItem>>)
                        .OptionsSource(&ContainerNames)
                        .InitiallySelectedItem(Selection)
                        .OnGenerateWidget_Lambda(GetItemWidget)
                        .OnSelectionChanged(this, &FCallInEditorContainerBPFunctionDetails::OnContainerSelectionChanged)
                        [
                            GetItemWidget(Selection)
                        ]
                ]
            +SHorizontalBox::Slot()
                .AutoWidth()
                .Padding(4, 2)
                [
                    SNew(SImage)
                        .Image(FAppStyle::GetBrush("Icons.Warning"))
                        .ToolTipText(INVTEXT("Disable 'Call In Editor' to prevent duplicating the button in the details panel."))
                        .Visibility_Lambda([this] ()
                            {
                                return HasConflictingCallInEditor() ? EVisibility::Visible : EVisibility::Collapsed;
                            })
                        .ColorAndOpacity(FSlateColor(FColor::Yellow))
                ]
        ];
}

TSharedPtr<FContainerListItem> FCallInEditorContainerBPFunctionDetails::BuildContainerNamesList(const FString& CurrentContainerName)
{
    static const UScriptStruct* ContainerPropertyStruct = FCallInEditorContainer::StaticStruct();
    TSharedPtr<FContainerListItem> NoContainerItem = MakeShared<FContainerListItem>(TEXT("[None]"), true);

    ContainerNames.Reset();
    ContainerNames.Add(NoContainerItem); // Default/None is always Index 0
        
    TSharedPtr<FContainerListItem> Selection;
    const UClass* CurrentClass = WeakBlueprint->GeneratedClass;
    while(CurrentClass != nullptr)
    {
        const FField* CurrentProperty = CurrentClass->ChildProperties;
        while (CurrentProperty != nullptr)
        {
            const FStructProperty* StructProperty = CastField<FStructProperty>(CurrentProperty);
            if (StructProperty != nullptr && StructProperty->Struct == ContainerPropertyStruct)
            {
                const FString CurrentPropertyName = CurrentProperty->GetName();
                ContainerNames.Add(MakeShared<FContainerListItem>(CurrentPropertyName));

                // Is current selection?
                if (CurrentContainerName == CurrentPropertyName)
                {
                    Selection = ContainerNames.Last();
                }
            }

            CurrentProperty = CurrentProperty->Next;
        }

        CurrentClass = CurrentClass->GetSuperClass();
    }

    if (CurrentContainerName.IsEmpty())
    {
        // We have no container at this time, select [None]
        Selection = NoContainerItem;
    }
    else if (!Selection.IsValid())
    {
        // We did not find our current value, add it to the list and select it. This can happen is a container was removed.
        Selection = MakeShared<FContainerListItem>(FString::Printf(TEXT("%s"), *CurrentContainerName), false);
        ContainerNames.Add(Selection);
    }

    return Selection;
}

bool FCallInEditorContainerBPFunctionDetails::HasConflictingCallInEditor() const
{
    UK2Node_FunctionEntry* FunctionNode = GetFunctionNode();

    return FunctionNode != nullptr && FunctionNode->MetaData.bCallInEditor;
}

UK2Node_FunctionEntry* FCallInEditorContainerBPFunctionDetails::GetFunctionNode() const
{
    if (DetailBuilder == nullptr || !WeakBlueprint.IsValid())
        return nullptr;

    TArray<TWeakObjectPtr<UEdGraph>> EditedFunctions = DetailBuilder->GetObjectsOfTypeBeingCustomized<UEdGraph>();
    if (EditedFunctions.Num() != 1)
        return nullptr;

    UEdGraph* FunctionGraph = EditedFunctions[0].Get();
    if (FunctionGraph != nullptr)
    {
        for (UEdGraphNode* Node : FunctionGraph->Nodes)
        {
            UK2Node_FunctionEntry* FunctionNode = Cast<UK2Node_FunctionEntry>(Node);
            if (FunctionNode != nullptr)
                return FunctionNode;
        }
    }

    return nullptr;
}

void FCallInEditorContainerBPFunctionDetails::SetContainerValue(UK2Node_FunctionEntry* FunctionNode, const FString& Value)
{
    FScopedTransaction Transaction(INVTEXT("Set Call In Editor Container"));
    WeakBlueprint->Modify();
    FunctionNode->Modify();

    if (Value.IsEmpty() || Value == ContainerNames[0]->ContainerName)
    {
        // None selected
        FunctionNode->MetaData.RemoveMetaData(CallInEditorContainerMeta);
    }
    else
    {
        FunctionNode->MetaData.SetMetaData(CallInEditorContainerMeta, Value);
    }

    FBlueprintEditorUtils::MarkBlueprintAsModified(WeakBlueprint.Get());
    DetailBuilder->ForceRefreshDetails();
    DetailBuilder = nullptr;
}

void FCallInEditorContainerBPFunctionDetails::OnContainerSelectionChanged(TSharedPtr<FContainerListItem> SelectedContainer, ESelectInfo::Type SelectInfo)
{
    UK2Node_FunctionEntry* FunctionNode = GetFunctionNode();
    if (FunctionNode == nullptr)
        return;

    SetContainerValue(FunctionNode, SelectedContainer->ContainerName);
}
