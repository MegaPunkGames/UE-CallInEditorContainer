// Copyright 2026 - MegaPunk Games Inc. - All Rights Reserved

#pragma once

#include "CallInEditorContainer.generated.h"

/*
 * This class is a details panel container/placeholder to change display order, visibility, etc. of CallInEditorContainer functions.
 * Within it's customization (See FCallInEditorContainerDetails), it will search for the flagged UFUNCTIONs to nest and set them up
 * properly. This class is an editor helper so it voluntarily doesn't hold any data. Therefore, it is recommended to put within
 * WITH_EDITORONLY_DATA preprocessor directives.
 */
USTRUCT(BlueprintType)
struct FCallInEditorContainer
{
    GENERATED_BODY()
};
