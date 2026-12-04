from pygments.lexer import RegexLexer, bygroups
from pygments.token import (Text, Comment, Keyword, Name, Operator, String, Whitespace)


class CageIniLexer(RegexLexer):
	name = "Cage INI"
	aliases = ["cageini"]
	tokens = {
		"root": [
			(r"[ \t]+", Whitespace),
			(r"#.*$", Comment.Single),
			(r"\[.*?\]", Keyword),
			(
				r"([^#=\n]*)(=)([^#\n]*)",
				bygroups(
					Name.Attribute,
					Operator,
					String
				)
			),
			(r"[^#\n]+", String),
			(r"\n", Text),
		]
	}
