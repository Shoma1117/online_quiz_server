#pragma once
#include <functional>
#include <memory>
#include <typeindex>
#include <unordered_map>

/// <summary>
/// サービスロケータの基底クラス
/// </summary>
class ServiceLocator
{
public:
    ServiceLocator() = default;
    virtual ~ServiceLocator() = default;

    /// <summary>
    /// クラスの登録
    /// </summary>
    /// <typeparam name="T"></typeparam>
    template<typename T>
    void Bind()
    {
        auto creator = []() -> std::shared_ptr<void>
        {
            return std::make_shared<T>();
        };

        creatorContext[typeid(T)] = creator;
    }

    /// <summary>
    /// インターフェイスありver
    /// </summary>
    /// <typeparam name="DerivativeClass">派生クラス</typeparam>
    /// <typeparam name="Interface">インターフェイス</typeparam>
    template<typename Interface, typename DerivativeClass>
    void Bind()
    {
        auto creator = []() -> std::shared_ptr<void>
        {
            return std::make_shared<DerivativeClass>();
        };

        creatorContext[typeid(Interface)] = creator;
    }

    /// <summary>
    /// 引数を渡してバインド（コンストラクタ引数を直接指定）
    /// </summary>
    /// <typeparam name="T"></typeparam>
    /// <typeparam name="Args">コンストラクタ引数の型</typeparam>
    /// <param name="args">コンストラクタに渡す引数</param>
    template<typename T, typename... Args>
    void Bind(Args... args)
    {
        auto creator = [args...]() -> std::shared_ptr<void>
            {
                return std::make_shared<T>(args...);
            };

        creatorContext[typeid(T)] = creator;
    }

    /// <summary>
    /// 既に作成済みのインスタンスを直接登録する
    /// コピー不可の引数（io_context等）を持つクラス用
    /// </summary>
    /// <typeparam name="T"></typeparam>
    /// <param name="instance">登録するインスタンス</param>
    template<typename T>
    void BindInstance(std::shared_ptr<T> instance)
    {
        cacheContext[typeid(T)] = instance;
    }

    /// <summary>
    /// クラスの取得
    /// </summary>
    /// <typeparam name="T"></typeparam>
    /// <returns></returns>
    template<typename T>
    std::shared_ptr<T> GetClass()
    {
        //すでにキャッシュされているなら同じものを返す
        auto cacheIt = cacheContext.find(typeid(T));
        if (cacheIt != cacheContext.end())
        {
            return std::static_pointer_cast<T>(cacheIt->second);
        }

        //まだ生成されていなければ新しく生成してキャッシュする
        auto creatorIt = creatorContext.find(typeid(T));
        if (creatorIt != creatorContext.end())
        {
            cacheContext[typeid(T)] = creatorIt->second();
            return std::static_pointer_cast<T>(cacheContext[typeid(T)]);
        }
        else
        {
            throw "error : Not Bind¥n";
        }
    }

    /// <summary>
    /// Bindされているものをすべて消す
    /// </summary>
    void Disable()
    {
        creatorContext.clear();
    }

protected:
    /// <summary>
    /// キャッシュしておくコンテナ
    /// </summary>
    std::unordered_map<std::type_index, std::shared_ptr<void>> cacheContext;

    /// <summary>
    /// 新しく作成するコンテナ
    /// </summary>
    std::unordered_map<std::type_index, std::function<std::shared_ptr<void>()>> creatorContext;
};