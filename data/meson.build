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
intltool_schema_cmd = [intltool_merge, '-s', '-u', '-c', intltool_cache, po_dir, '@INPUT@', '@OUTPUT@']
intltool_xml_cmd = [intltool_merge, '-x', '-u', '-c', intltool_cache, po_dir, '@INPUT@', '@OUTPUT@']

gconfschemadir = planner_sysconfdir / 'gconf' / 'schemas'
schema_file = 'planner.schemas'

custom_target(
  schema_file,
  input: schema_file + '.in',
  output: schema_file,
  command: intltool_schema_cmd,
  install: true,
  install_dir: gconfschemadir,
)

meson.add_install_script(
  'meson_gconf.py',
  gconfschemadir,
  schema_file,
)

subdir('mime') # relies on intltool variables from above
