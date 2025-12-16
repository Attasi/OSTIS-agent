#pragma once
#include <sc-memory/sc_agent.hpp>

class FindMinCamerasAgent : public ScActionInitiatedAgent
{
public:
    FindMinCamerasAgent();
    ScAddr GetActionClass() const override;
    ScResult DoProgram(ScAction & action) override;
};