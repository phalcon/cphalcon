<?php

/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

// These are priority files, their contents must be put into phalcon.c before any other source files

return [
    'phalcon/annotations/scanner.h',
    'phalcon/annotations/annot.h',
    'phalcon/mvc/model/orm.h',
    'phalcon/mvc/model/query/scanner.h',
    'phalcon/mvc/model/query/phql.h',
    'phalcon/mvc/view/engine/volt/scanner.h',
    'phalcon/mvc/view/engine/volt/volt.h',
    'phalcon/mvc/model/query/parser.php.h',
    'phalcon/mvc/model/query/parser.php.inc.h',
    'phalcon/mvc/view/engine/volt/parser.php.h',
    'phalcon/mvc/view/engine/volt/parser.php.inc.h',
    'phalcon/annotations/parser.php.h',
    'phalcon/annotations/parser.php.inc.h',
    'phalcon/mvc/url/utils.h',
    'kernel/main.h',
    'kernel/memory.h',
    'kernel/static.h',
    'kernel/exception.h',
    'kernel/hash.h',
    'kernel/debug.h',
    'kernel/backtrace.h',
    'kernel/object.h',
    'kernel/array.h',
    'kernel/extended/array.h',
    'kernel/extended/fcall.h',
    'kernel/string.h',
    'kernel/fcall.h',
    'kernel/require.h',
    'kernel/file.h',
    'kernel/operators.h',
    'kernel/concat.h',
    'kernel/math.h',
    'kernel/variables.h',
    'kernel/filter.h',
    'kernel/iterator.h',
    'kernel/time.h',
    'kernel/exit.h',
    'kernel/generator.h',
    'kernel/buffer.h',
    'kernel/main.c',
    'kernel/memory.c',
    'kernel/exception.c',
    'kernel/hash.c',
    'kernel/debug.c',
    'kernel/backtrace.c',
    'kernel/object.c',
    'kernel/array.c',
    'kernel/extended/array.c',
    'kernel/extended/fcall.c',
    'kernel/string.c',
    'kernel/fcall.c',
    'kernel/require.c',
    'kernel/file.c',
    'kernel/operators.c',
    'kernel/concat.c',
    'kernel/math.c',
    'kernel/variables.c',
    'kernel/filter.c',
    'kernel/iterator.c',
    'kernel/time.c',
    'kernel/exit.c',
    'kernel/generator.c',
    'kernel/buffer.c',
    'kernel/static.c',
];
