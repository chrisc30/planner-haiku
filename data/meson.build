subdir('glade')
subdir('images')
subdir('ui')
subdir('dtd')
subdir('stylesheets')
#subdir('mime')
subdir('sql')
install_man('planner.1')
i18n.merge_file(
  input: 'planner.desktop.in',
  output: 'planner.desktop',
  type: 'desktop',
  po_dir: po_dir,
  install: true,
  install_dir: planner_datadir / 'applications',
)

intltool_merge = find_program('intltool-merge')
intltool_cache = po_dir / '.intltool-merge-cache'
intltool_xml_cmd = [intltool_merge, '-x', '-u', '-c', intltool_cache, po_dir, '@INPUT@', '@OUTPUT@']

schema_file = 'org.gnome.Planner.gschema.xml'
install_data(
  schema_file,
  install_dir: planner_datadir / 'glib-2.0' / 'schemas',
)

install_data(
  'planner.convert',
  install_dir: planner_datadir / 'GConf' / 'gsettings',
)

subdir('mime') # relies on intltool variables from above
