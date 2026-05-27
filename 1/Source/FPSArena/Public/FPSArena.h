#pragma once

#include "Modules/ModuleManager.h"

class FFPSArenaModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
