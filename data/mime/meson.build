mime_xml_file = 'org.gnome.Planner.xml'

planner_mimedir = planner_datadir / 'mime' / 'packages'

i18n.merge_file(
  mime_xml_file,
  input: mime_xml_file + '.in',
  output: mime_xml_file,
  po_dir: po_dir,
  data_dirs: meson.current_source_dir(),
  install: true,
  install_dir: planner_mimedir,
)
