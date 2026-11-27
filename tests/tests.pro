TEMPLATE = subdirs
CONFIG += ordered

SUBDIRS += core_tests interaction_tests interface_tests plugin_tests infrastructure_tests

core_tests.file = $$PWD/core_tests.pro
interaction_tests.file = $$PWD/interaction_tests.pro
interface_tests.file = $$PWD/interface_tests.pro
plugin_tests.file = $$PWD/plugin_tests.pro
infrastructure_tests.file = $$PWD/infrastructure_tests.pro
