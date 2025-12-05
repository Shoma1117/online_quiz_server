#pragma once
#include "ServiceLocator.h"

/// <summary>
///　プロジェクト内で常に存在するサービスロケータ
/// </summary>
class ProjectContext : public ServiceLocator
{
public:
    //シングルトン
    static ProjectContext& instance() 
    {
        static ProjectContext instance;
        return instance;
    }

    ProjectContext(const ProjectContext&) = delete;
    ProjectContext& operator=(const ProjectContext&) = delete;

private:
    ProjectContext() = default;
};