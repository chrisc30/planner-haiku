libplanner_app_srcs = [
  'eel-canvas-rect.c',
  'dummy-canvas-item.c',
  'planner-application.c',
  'planner-assignment-model.c',
  'planner-conf-gconf.c',
  'planner-calendar.c',
  'planner-calendar-dialog.c',
  'planner-calendar-selector.c',
  'planner-canvas-line.c',
  'planner-cell-renderer-date.c',
  'planner-cell-renderer-list.c',
  'planner-cell-renderer-popup.c',
  'planner-cmd-manager.c',
  'planner-column-dialog.c',
  'planner-day-type-dialog.c',
  'planner-default-week-dialog.c',
  'planner-format.c',
  'planner-group-dialog.c',
  'planner-group-model.c',
  'planner-list-model.c',
  'planner-phase-dialog.c',
  'planner-plugin.c',
  'planner-plugin-loader.c',
  'planner-popup-button.c',
  'planner-popup-entry.c',
  'planner-predecessor-model.c',
  'planner-print-dialog.c',
  'planner-print-job.c',
  'planner-project-properties.c',
  'planner-property-dialog.c',
  'planner-property-model.c',
  'planner-resource-cmd.c',
  'planner-resource-dialog.c',
  'planner-resource-input-dialog.c',
  'planner-scale-utils.c',
  'planner-sidebar.c',
  'planner-table-print-sheet.c',
  'planner-task-cmd.c',
  'planner-task-date-widget.c',
  'planner-task-dialog.c',
  'planner-task-input-dialog.c',
  'planner-util.c',
  'planner-view.c',
  'planner-window.c',
  'planner-working-time-dialog.c',
]

gantt_task_srcs = [
  'planner-gantt-background.c',
  'planner-gantt-header.c',
  'planner-gantt-model.c',
  'planner-task-tree.c',
  'planner-task-popup.c',
  'planner-relation-arrow.c',
  'planner-gantt-chart.c',
  'planner-gantt-print.c',
  'planner-gantt-row.c',
  'planner-gantt-view.c',
  'planner-task-view.c',
]

resource_srcs = [
  'planner-resource-view.c',
]

usage_srcs = [
  'planner-usage-view.c',
  'planner-usage-chart.c',
  'planner-usage-model.c',
  'planner-usage-row.c',
  'planner-usage-tree.c',
]
planner_marshal_srcs = gnome.genmarshal('planner-marshal',
  sources: 'planner-marshal.list',
  prefix: 'planner_marshal',
)
planner_inc = include_directories('.')

libplanner_app_library = static_library('libplannerapp',
  [libplanner_app_srcs, gantt_task_srcs, resource_srcs, usage_srcs, planner_marshal_srcs],
  dependencies: [planner_deps, m_dep],
  include_directories: [toplevel_inc, planner_inc],
  install: false,
)
libplanner_app_dep = declare_dependency(
  link_with: libplanner_app_library,
  include_directories: planner_inc,
  dependencies: [planner_deps, libplanner_dep],
)
planner_app = executable('planner',
  ['planner-main.c'],
  dependencies: [libplanner_app_dep, planner_deps, libplanner_dep],
  export_dynamic: true,
  include_directories: [toplevel_inc],
  install: true,
)

if gda_dep.found()
  libsql_plugin_srcs = [ 'planner-sql-plugin.c' ]
  libsql_plugin_module = shared_module('sql-plugin', [libsql_plugin_srcs],
    dependencies: [planner_deps, gda_dep],
    include_directories: [toplevel_inc],
    install: true,
    install_dir: join_paths(get_option('libdir'), 'planner/plugins'),
  )
endif

if pygtk_dep.found() and python_dep.found()
  libpython_plugin_srcs = [ 'planner-python-plugin.c' ]
  libpython_plugin_module = shared_module('python-plugin', [libpython_plugin_srcs],
    dependencies: [planner_deps, pygtk_dep, python_dep],
    include_directories: [toplevel_inc],
    install: true,
    install_dir: join_paths(get_option('libdir'), 'planner/plugins'),
  )
endif

if libeds_dep.found()
  libeds_plugin_srcs = [ 'planner-eds-plugin.c' ]
  libeds_plugin_module = shared_module('eds-plugin', [libeds_plugin_srcs],
    dependencies: [planner_deps, libeds_dep],
    include_directories: [toplevel_inc],
    install: true,
    install_dir: join_paths(get_option('libdir'), 'planner/plugins'),
  )
endif

libhtml_plugin_srcs = [ 'planner-html-plugin.c' ]
libhtml_plugin_module = shared_module('html-plugin',
  [libhtml_plugin_srcs],
  dependencies: [planner_deps],
  include_directories: [toplevel_inc],
  install: true,
  install_dir: join_paths(get_option('libdir'), 'planner/plugins'),
)

libxmlplanner_plugin_srcs = [ 'planner-xml-planner-plugin.c' ]
libxmlplanner_plugin_module = shared_module('xmlplanner-plugin',
  [libxmlplanner_plugin_srcs],
  dependencies: [planner_deps],
  include_directories: [toplevel_inc],
  install: true,
  install_dir: join_paths(get_option('libdir'), 'planner/plugins'),
)

libmsp_plugin_srcs = [ 'planner-msp-plugin.c' ]
libmsp_plugin_module = shared_module('msp-plugin',
  [libmsp_plugin_srcs],
  dependencies: [planner_deps],
  include_directories: [toplevel_inc],
  install: true,
  install_dir: join_paths(get_option('libdir'), 'planner/plugins'),
)
