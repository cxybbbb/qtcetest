TEMPLATE = subdirs
CONFIG += ordered

SUBDIRS += plugins services core controllers app tests

plugins.subdir = src/plugins
services.subdir = src/services
core.subdir = src/core
core.depends = plugins
controllers.subdir = src/controllers
controllers.depends = core
app.subdir = src/app
app.depends = plugins services core controllers
tests.subdir = tests
tests.depends = plugins services core controllers
