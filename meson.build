project('planner',
  'c',
  version: '0.14.6',
  license: 'GPL-2+',
  meson_version: '>= 0.48.0',
)

cc = meson.get_compiler('c')
pygobject_codegen = find_program('pygobject-codegen-2.0', required: get_option('python'))

i18n = import('i18n')
gnome = import('gnome')
pymod = import('python')

po_dir = join_paths(meson.source_root(), 'po')

conf_data = configuration_data()
conf_data.set('GETTEXT_PACKAGE', '"@0@"'.format(meson.project_name()))
conf_data.set('VERSION', '"@0@"'.format(meson.project_version()))
conf_data.set('GNOMELOCALEDIR', '"@0"'.format(join_paths(get_option('prefix'),get_option('localedir'))))
conf_data.set('PLUGINDIR', '"@0@"'.format(join_paths(get_option('prefix'),get_option('libdir'), 'planner/plugins')))
conf_data.set('STORAGEMODULEDIR', '"@0@"'.format(join_paths(get_option('prefix'),get_option('libdir'), 'planner/storage-modules')))
conf_data.set('FILEMODULESDIR', '"@0@"'.format(join_paths(get_option('prefix'),get_option('libdir'), 'planner/file-modules')))
conf_data.set('DATADIR', '"@0@"'.format(join_paths(get_option('prefix'),get_option('datadir'), 'planner')))
configure_file(
  output: 'config.h',
  configuration: conf_data,
)
toplevel_inc = include_directories('.')

eds_req = '>= 3.6'

glib_dep = dependency('glib-2.0', version: '>= 2.38.0')
gmodule_dep = dependency('gmodule-2.0')
gobject_dep = dependency('gobject-2.0')
gtk_dep = dependency('gtk+-2.0', version: '>= 2.24.0')
gnomecanvas_dep = dependency('libgnomecanvas-2.0', version: '>=2.10.0')
glade_dep = dependency('libglade-2.0', version: '>= 2.3.0')
gconf_dep = dependency('gconf-2.0', version: '>= 2.10.0')
libxml_dep = dependency('libxml-2.0', version: '>= 2.6.27')
xslt_dep = dependency('libxslt', version: '>= 1.1.23')
exslt_dep = dependency('libexslt')
m_dep = cc.find_library('m', required: false)

gda_dep = dependency('libgda-5.0', version: '>= 1.0', required: get_option('database-gda'))
pygobject_dep = dependency('pygobject-2.0', required: get_option('python'))
pygtk_dep = dependency('pygtk-2.0', version: '>= 2.6.0', required: get_option('python'))
if pygtk_dep.found()
  pygtk_defsdir = pygtk_dep.get_pkgconfig_variable('defsdir')
endif
python = pymod.find_installation('python2', required: get_option('python'))
python_dep = python.dependency()

libecal_dep = dependency('libecal-1.2', version: eds_req, required: get_option('eds'))
libebook_dep = dependency('libebook-1.2', version: eds_req, required: get_option('eds'))
have_eds = false
if libecal_dep.found() and libebook_dep.found()
  have_eds = true
endif

libplanner_deps = [glib_dep, gmodule_dep, gobject_dep, libxml_dep, m_dep,]
planner_deps = [glib_dep, gobject_dep, gmodule_dep, gtk_dep, gnomecanvas_dep, glade_dep, gconf_dep]

subdir('po')
subdir('libplanner')
subdir('src')
subdir('data')
subdir('examples')
subdir('tests')
if python_dep.found() and pygobject_codegen.found()
  subdir('python')
endif
