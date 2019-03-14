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
  install_dir: join_paths(get_option('datadir'), 'applications'),
)
