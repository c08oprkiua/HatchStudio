#pragma once

#include <Studio/Editors/ResourceEditor.hpp>
#include <UI/Controls/SplitContainer.hpp>
#include <UI/Controls/Label.hpp>

struct AnimationEditor : Studio::ResourceEditor {

    SplitContainer *SplitL;
    SplitContainer *SplitR;

    int CurrentAnimIdx;
    int CurrentFrameIdx;


    virtual void New();
    virtual bool Open();
    virtual bool Save();
    virtual int GetEditorType();

    AnimationEditor();
    ~AnimationEditor();

};
