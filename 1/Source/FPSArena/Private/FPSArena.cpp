#include "FPSArena.h"
#include "Modules/ModuleManager.h"

#define LOCTEXT_NAMESPACE "FFPSArenaModule"

void FFPSArenaModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file.
	UE_LOG(LogTemp, Warning, TEXT("FPSArena Module Started"));
}

void FFPSArenaModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this before unloading the module.
	UE_LOG(LogTemp, Warning, TEXT("FPSArena Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FFPSArenaModule, FPSArena)
