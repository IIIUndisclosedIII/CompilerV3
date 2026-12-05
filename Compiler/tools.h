#pragma once
#include <stack>
#include <span>
#include <vector>

namespace xtd
{
	template<class T>
	struct ConsumableSpan
	{
	private:
		std::stack<std::span<const T>> m_savepoints;
		std::span<const T> m_span;

	public:

		ConsumableSpan(std::span<const T> s) : m_span(s) {}

		auto CreateSavePoint()
		{
			m_savepoints.push(m_span);
			return onDelete([span = m_span, &savepoints = m_savepoints]
				{
					if (savepoints.top().data() == span.data())
					{
						savepoints.pop();
					}
				});
		};

		void RestoreLastSavePoint()
		{
			m_span = m_savepoints.top();
		}

		void DeleteLastSavePoint()
		{
			m_savepoints.pop();
		}

		bool IsEmpty() const
		{
			return m_span.empty();
		}

		const T& Peek()
		{
			return m_span.front();
		}

		T Consume()
		{
			auto& s = m_span[0];
			m_span = m_span.subspan(1);
			return s;
		}


	};

}
