#pragma once
#include <cstdint>
#include <source_location>
#include <vector>
#include <string>
#include <map>
#include "classes.h"
#include <format>
#include <filesystem>

namespace msgs
{
	class UnspecifiedError
	{
	public:
		std::wstring ToString() const
		{
			return L"Unspecified error";
		}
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
		
		std::wstring ToString() const
		{
			return std::format(L"Skipped unknown token: {}", m_token);
		}
	};
	class MissingClosingTag
	{
		wchar_t m_token;
		MissingClosingTag(wchar_t w)
			: m_token(w)
		{

		}
	public:
		static MissingClosingTag WithToken(wchar_t w)
		{
			return MissingClosingTag(w);
		}
		
		std::wstring ToString() const
		{
			return std::format(L"Missing Closing Tag : {}", m_token);
		}
	};

}

class Msg : public xtd::OneOf<msgs::UnspecifiedError, msgs::SkippedToken, msgs::MissingClosingTag>
{
public:
	using xtd::OneOf<msgs::UnspecifiedError, msgs::SkippedToken, msgs::MissingClosingTag>::OneOf;
	std::wstring ToString() const
	{
		return Invoke([](const auto& msg) -> std::wstring
			{
				return msg.ToString();
			});
	}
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

	std::wstring ToString() const
	{
		return m_msg.ToString();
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

	static std::wstring AsOutputLine(const std::source_location& l)
	{
		const std::string_view fn(l.function_name());
		return std::format(L"{} {} {} :", std::filesystem::path(l.file_name()).wstring(),std::wstring(fn.begin(), fn.end()),l.line());
	}
	static std::wstring AsOutputLog()
	{
		std::wstring r;
		for (const auto& [s, info] : m_logs)
		{
			r += AsOutputLine(s) + info.ToString() + L"\r\n";
		}
		return r;
	}
	static void Clear()
	{
		m_logs.clear();
		m_highlights.clear();
	}
};
