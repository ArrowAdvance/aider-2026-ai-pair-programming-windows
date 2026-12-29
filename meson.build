project('aider_2026', 'c', version : '0.86.0', default_options : ['c_std=c11', 'warning_level=3'])

c = meson.get_compiler('c')
deps = [dependency('threads')]

executable('aider_2026', 'bin/main.c', 'src/input.c', dependencies : deps, install : true)
