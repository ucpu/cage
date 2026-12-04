# Configuration file for the Sphinx documentation builder.
#
# For the full list of built-in configuration values, see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

# -- Project information -----------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#project-information

project = 'Cage'
copyright = '2026, Tomáš Malý'
author = 'Tomáš Malý'

# -- General configuration ---------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#general-configuration

extensions = [
    'sphinx.ext.apidoc',
    'sphinx.ext.autodoc',
    'sphinx.ext.autosectionlabel',
    'sphinx.ext.githubpages',
    'sphinx_design',
    'sphinx_copybutton',
]

templates_path = ['_templates']
exclude_patterns = []
autosectionlabel_prefix_document = True

# -- Options for HTML output -------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#options-for-html-output

html_theme = 'furo'
html_static_path = ['_static']


# -- styles for syntax highlighting (all languages) -------------------------------------------------

pygments_style = "tango"
pygments_dark_style = "lightbulb"

# -- syntax highlighting for cage ini files -------------------------------------------------

import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent / "_ext"))
from cage_ini import CageIniLexer
def setup(app):
    app.add_lexer("cageini", CageIniLexer)
