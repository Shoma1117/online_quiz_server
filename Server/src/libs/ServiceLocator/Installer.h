#pragma once

/// <summary>
/// サービスロケータにクラスを登録するクラスの基底クラス
/// </summary>
class IInstaller
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	IInstaller() = default;

	/// <summary>
	/// デストラクタ
	/// </summary>
	virtual ~IInstaller() = default;

	/// <summary>
	/// クラスを登録する
	/// </summary>
	virtual void InstallBindings() = 0;
};