#pragma once
#include <list>
#include <functional>
#include <memory>
#include "Observer.h"

/// <summary>
/// 購読解除用クラス
/// </summary>
/// <typeparam name="T"></typeparam>
template <class T>
class Disposable
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="observers"></param>
	/// <param name="observer"></param>
	Disposable(std::list<std::pair<std::function<bool()>, std::shared_ptr<Observer<T>>>>* observers
		, std::pair<std::function<bool()>, std::shared_ptr<Observer<T>>>* observer)
		: observers(observers)
		, observer(observer)
	{

	}

	/// <summary>
	/// デストラクタ
	/// </summary>
	virtual ~Disposable() = default;

	/// <summary>
	/// オブザーバー内の要素を削除する
	/// </summary>
	void Dispose() {
		observers->remove_if([this](const auto& pair) {
			return pair.second == observer->second;
			});
	}

private:
	//全てのオブザーバー
	std::list<std::pair<std::function<bool()>, std::shared_ptr<Observer<T>>>>* observers;

	//購読解除したいオブザーバー
	std::pair<std::function<bool()>, std::shared_ptr<Observer<T>>>* observer;
};