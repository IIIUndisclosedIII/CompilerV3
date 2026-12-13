#pragma once
#include <cstdint>
#include <source_location>
#include <vector>
#include <string>
#include <map>
#include "classes.h"

namespace msgs
{
	class UnspecifiedError
	{
	};

	class SkippedToken
	{
		wchar_t m_token;
		SkippedToken(wchar_t w)
			: m_token(w)
		{

		}
	public:
		static SkippedToken WithToken(wchar_t w)
		{
			return SkippedToken(w);
		}
	};
}

class Msg : xtd::OneOf<msgs::UnspecifiedError, msgs::SkippedToken>
{
public:
	using xtd::OneOf<msgs::UnspecifiedError, msgs::SkippedToken>::OneOf;
};

enum class Severity
{
	unspecified,
};

class Info
{
	Msg m_msg;
	Severity m_severity = Severity::unspecified;
public:

	static Info Empty()
	{
		return {};
	}

	Info WithMsg(Msg m)
	{ 
		auto c = *this;
		c.m_msg = m;
		return c;
	}

	Info WithSeverity(Severity s)
	{
		auto c = *this;
		c.m_severity = s;
		return c;
	}


};
class Highlight
{
	std::uint64_t m_from;
	std::uint64_t m_to;
	int m_color;
	Msg m_hint;

	static Highlight Empty()
	{
		return Highlight{};
	}

	Highlight WithLocation(std::uint64_t f, std::uint64_t t)
	{
		auto c = *this;
		c.m_from = f;
		c.m_to = t;
		return c;
	}

	Highlight WithHint(Msg hint)
	{
		auto c = *this;
		c.m_hint = hint;
		return c;
	}

	Highlight WithColor(int color)
	{
		auto c = *this;
		c.m_color = color;
		return c;
	}


};
class Out
{
private:

	static inline std::vector<std::tuple<std::source_location,Info>> m_logs;
	static inline std::vector<Highlight> m_highlights;

public:
	static void Print(const Info& msg, std::source_location s = std::source_location::current())
	{
		m_logs.push_back(std::tuple(s, msg));
	}

	static void Highlight(Highlight l)
	{		
		m_highlights.push_back(l);
	}
};
