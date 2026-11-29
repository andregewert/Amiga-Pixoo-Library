#!/usr/bin/env python3
# mkdist.py - builds the Aminet archive PixooLib.lha from the built tree
#
# Copyright (c) 2026 André Gewert <agewert@ubergeek.de>, MIT License
#
# Creates dist/PixooLib/ with the library, PixooCtl, the demo, the Aminet
# readme (English and German; the README*.md only live in Source/), the
# developer files (headers, fd, sfd and the AmigaGuide reference of the
# public headers, build/pixoo.library.guide from "make guide") and the
# sources, adds the Workbench icons from package/icons, then packs it with
# lha. Common parts come from amiga-devkit/tools/distlib.py. Run "make dist"
# (needs doxygen and jlha or lha). Amiga browsers cannot show Doxygen's
# HTML, so the archive has no HTML reference.

import os, shutil, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'amiga-devkit', 'tools'))
from distlib import copy, copytree, copy_devkit, pack  # noqa: E402

NAME = 'PixooLib'
DIST = os.path.join(ROOT, 'dist')
PKG = os.path.join(DIST, NAME)

# The icons are finished files (GlowIcons by Martin "Mason" Merz, see
# LICENSE): package/icons/PixooLib.info is the archive's drawer, everything
# below package/icons/PixooLib/ lies where its file lies in the archive.
# Default tools and tooltypes are part of the files (Install: Installer,
# APPNAME=pixoo.library; readme, LICENSE and guide: MultiView). The demo
# pictures and the Source tree have no icons.
ICONS = os.path.join(ROOT, 'package', 'icons')


def add_icons():
    """ copy the icons next to their files; an icon without its file
        (renamed or dropped) stops the build                           """
    for top, _, files in os.walk(ICONS):
        for f in sorted(files):
            src = os.path.join(top, f)
            rel = os.path.relpath(src, ICONS)
            target = os.path.join(DIST, rel[:-len('.info')])
            if not f.endswith('.info') or not os.path.exists(target):
                sys.exit('icon without a file in the archive: package/icons/' + rel)
            copy(src, target + '.info')


def main():
    b = lambda *p: os.path.join(ROOT, *p)
    p = lambda *q: os.path.join(PKG, *q)
    shutil.rmtree(DIST, ignore_errors=True)
    os.makedirs(PKG)

    copy(b('package', NAME + '.readme'), p(NAME + '.readme'))
    copy(b('package', 'Install'), p('Install'))
    copy(b('LICENSE'), p('LICENSE'))
    copy(b('bin', 'pixoo.library'), p('Libs', 'pixoo.library'))
    copy(b('bin', 'PixooCtl'), p('PixooCtl'))
    copytree(b('demo'), p('Demo'))

    dev = p('Developer')
    for d in ('libraries', 'clib', 'proto', 'inline'):
        copytree(b('include', d), os.path.join(dev, 'include', d))
    copytree(b('include', 'fd'), os.path.join(dev, 'fd'))
    copytree(b('sfd'), os.path.join(dev, 'sfd'))
    copy(b('build', 'pixoo.library.guide'), os.path.join(dev, 'pixoo.library.guide'))

    # sources in the layout of the repository, so "make" works there
    src = p('Source')
    for d in ('src', 'include', 'sfd', 'test', 'tools', 'demo', 'package'):
        copytree(b(d), os.path.join(src, d), ignore=('__pycache__', 'hosttest'))
    for f in ('Makefile', 'README.md', 'README.de.md', 'CLAUDE.md', 'LICENSE', '.gitignore',
              '.editorconfig'):
        if os.path.exists(b(f)):
            copy(b(f), os.path.join(src, f))
    copy_devkit(os.path.join(src, 'amiga-devkit'))

    add_icons()

    pack(DIST, NAME)


if __name__ == '__main__':
    main()
