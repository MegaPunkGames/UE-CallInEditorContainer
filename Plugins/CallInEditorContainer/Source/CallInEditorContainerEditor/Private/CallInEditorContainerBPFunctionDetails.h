// Copyright 2025-2026 - MegaPunk Games Inc. - All Rights Reserved

#pragma once

#include "IDetailCustomization.h"
#include "K2Node_FunctionEntry.h"

struct FContainerListItem
{
    FString ContainerName;
    bool bIsValid = true;

    FSlateColor GetRenderColor() const
    {
        return FSlateColor(bIsValid ? FColor::White : FColor::Red);
    }
};

/**
 * 
 */
class FCallInEditorContainerBPFunctionDetails : public IDetailCustomization
{
public:
    static TSharedPtr<IDetailCustomization> MakeInstance(TSharedPtr<IBlueprintEditor> BlueprintEditor);

    FCallInEditorContainerBPFunctionDetails(const TWeakPtr<IBlueprintEditor>& InBlueprintEditor, TWeakObjectPtr<UBlueprint>&& InBlueprint) :
        BlueprintEditor(InBlueprintEditor), Blueprint(MoveTemp(InBlueprint))
    {   
    }

    virtual void CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder) override;

private:
    static UK2Node_FunctionEntry* GetFunctionNode(UObject* EditedFunction);
    TSharedPtr<FContainerListItem> BuildContainerNamesList(const FString& CurrentContainerName);

    void OnContainerSelectionChanged(TSharedPtr<FContainerListItem> ContainerName, ESelectInfo::Type SelectInfo) const;

    TWeakPtr<IBlueprintEditor> BlueprintEditor;
    TWeakObjectPtr<UBlueprint> Blueprint;
    IDetailLayoutBuilder* DetailBuilder = nullptr;
    TArray<TSharedPtr<FContainerListItem>> ContainerNames = { MakeShared<FContainerListItem>(TEXT("None")) };
};
