#pragma once
#include <list>
#include <functional>
#include <memory>
#include "Observer.h"
#include "Disposable.h"

template <class T>
class Observable
{
public:
	/// <summary>
	/// コンストラクタ
	/// </summary>
	Observable()
		:defaultFilter([]() { return true; })
		, filter(defaultFilter) {}

	/// <summary>
	/// デストラクタ
	/// </summary>
	virtual ~Observable() = default;

	/// <summary>
	/// フィルタリング
	/// </summary>
	template <class Self>
	Self& Where(this Self& self, std::function<bool()> func)
	{
		self.filter = func;
		return self;
	}

	/// <summary>
	/// 購読する
	/// </summary>
	std::shared_ptr<Disposable<T>> Subscribe(std::function<void(T value)> function)
	{
		std::shared_ptr<Observer<T>> observer = std::make_shared<Observer<T>>(function);

		//重複チェック
		bool isDuplication = false;
		for (const auto& itr : observers)
		{
			if (observer == itr.second)
			{
				isDuplication = true;
				break;
			}
		}

		if (!isDuplication)
		{
			observers.push_back(std::make_pair(filter, observer));
		}

		filter = defaultFilter;

		auto& lastPair = observers.back();
		return std::make_shared<Disposable<T>>(&observers, &lastPair);
	}

	/// <summary>
	/// イベント発火
	/// </summary>
	void OnNext(T value)
	{
		for (const auto& itr : observers)
		{
			if (itr.first())
			{
				itr.second->OnNext(value);
			}
		}
	}

protected:
	//フィルタリングがされなかった時呼ばれる。常にtrueを返す
	std::function<bool()> defaultFilter;

	//フィルタリング用の関数
	std::function<bool()> filter;

	//フィルタリング関数とObserverのペア
	std::list<std::pair<std::function<bool()>, std::shared_ptr<Observer<T>>>> observers;
};

