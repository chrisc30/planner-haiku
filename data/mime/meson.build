mime_xml_file = 'planner.xml'

planner_mimedir = planner_datadir / 'mime' / 'packages'

custom_target(
  mime_xml_file,
  input: mime_xml_file + '.in',
  output: mime_xml_file,
  command: intltool_xml_cmd,
  install: true,
  install_dir: planner_mimedir,
)
