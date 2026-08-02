// Copyright 2025-2026 - MegaPunk Games Inc. - All Rights Reserved

#pragma once

#include "IDetailCustomization.h"

/**
 * 
 */
class FCallInEditorContainerBPDetails : public IDetailCustomization
{
public:
    static TSharedPtr<IDetailCustomization> MakeInstance(TSharedPtr<IBlueprintEditor> BlueprintEditor);

    FCallInEditorContainerBPDetails(TWeakObjectPtr<UBlueprint>&& InBlueprint) : WeakBlueprint(MoveTemp(InBlueprint))
    {
    }
    
    virtual void PendingDelete() override;
    virtual void CustomizeDetails(IDetailLayoutBuilder& InDetailBuilder) override;

private:
    FProperty* GetVariableProperty() const { FBPVariableDescription* _; return GetVariableProperty(_); }
    FProperty* GetVariableProperty(FBPVariableDescription*& OutVariableDescription) const;

    void UpdateMetaData(FProperty* Property, FBPVariableDescription* Description, const FString& Value, FName MetaDataKey, const wchar_t* TransactionDescription);
    void SetVisibilityFlag(FProperty* Property, FBPVariableDescription* Description, EPropertyFlags PropertyFlags, bool bSetFlag, const wchar_t* TransactionDescription);
    void MarkBlueprintModifiedAndRefresh();

    TWeakObjectPtr<UBlueprint> WeakBlueprint;
    IDetailLayoutBuilder* DetailBuilder = nullptr;
};
