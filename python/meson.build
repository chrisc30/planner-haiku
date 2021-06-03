#pygobject-codegen --override plannerui.override --load-types plannerui-arg-types.py --register $(PYGTK_DEFSDIR)/gtk-types.def --prefix plannerui plannerui.defs > gen-plannerui.c

pygobject_gen = generator(pygobject_codegen,
  capture: true,
  output: '@BASENAME@.c',
  arguments: [
    '--override', '@0@/@BASENAME@.override'.format(meson.current_source_dir()),
    '--load-types', '@0@/planner-arg-types.py'.format(meson.current_source_dir()),
    '--register', '@0@/gtk-types.defs'.format(pygtk_defsdir),
    '--prefix', '@BASENAME@',
    '@INPUT@',
  ]
)

plannerui_gen = pygobject_gen.process('plannerui.defs')
plannerui_module = python.extension_module('plannerui', ['planneruimodule.c', plannerui_gen],
  dependencies: [ pygobject_dep, python_dep, libplanner_dep, planner_deps],
  link_args: [ '-export-symbols-regex initplannerui'],
  include_directories: [toplevel_inc, planner_inc],
  install: true,
  install_dir: python.get_install_dir()
)

planner_gen = pygobject_gen.process('planner.defs')
planner_module = python.extension_module('planner', ['plannermodule.c', planner_gen],
  dependencies: [ pygobject_dep, python_dep, libplanner_dep, planner_deps],
  link_args: [ '-export-symbols-regex initplanner'],
  include_directories: [toplevel_inc, planner_inc],
  install: true,
  install_dir: python.get_install_dir()
)
