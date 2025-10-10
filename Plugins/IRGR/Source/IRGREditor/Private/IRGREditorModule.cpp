#include "Modules/ModuleManager.h"

class FIRGREditorModule : public IModuleInterface
{
public:
    virtual void StartupModule() override {}
    virtual void ShutdownModule() override {}
};

IMPLEMENT_MODULE(FIRGREditorModule, IRGREditor)
