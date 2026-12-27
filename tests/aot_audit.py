"""Run with python3 tests/aot_audit.py. No translated assets required."""
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'tools'))
from aot_audit import audit, require_complete, REQUIRED


class Coverage(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.src = Path(tmp.name)/'yuri'/'main'
        self.src.mkdir(parents=True)

    def generate(self, *entries, body=''):
        pcs = [0x75683e, *entries]
        (self.src/'manifest.json').write_text(json.dumps({'blocks.cpp': pcs}))
        (self.src/'blocks.cpp').write_text(''.join(
            f'void fn_{pc:08x}(X86 *c) {{ {body if i == 0 else ""} }}\n'
            for i,pc in enumerate(pcs)))

    def test_indirect_renderer(self):
        self.generate(*(set(REQUIRED['yuri']) - {0x757980}), body='recomp_call(c, t_);')
        report = audit(self.src, True)
        self.assertEqual(report['missing'], [('0x0','0x757980','voxel')])
        self.assertEqual(report['computed'], [('0x75683e','call','t_')])
        with self.assertRaisesRegex(ValueError,'757980'):
            require_complete(self.src)
        self.generate(*REQUIRED['yuri'], body='recomp_call(c, t_);')
        self.assertFalse(require_complete(self.src)['missing'])

    def test_direct_and_derived(self):
        self.generate(*REQUIRED['yuri'], body='recomp_jump(c, 0x410101u); recomp_call(c, 0x410102); TAIL_FN(00410103);')
        (self.src/'coverage.json').write_text('{"roots":[4260100]}')
        self.assertEqual([b for _,b,_ in audit(self.src)['missing']],
                         ['0x410104','0x410101','0x410102','0x410103'])

    def test_bad_definitions(self):
        self.generate(body='recomp_unmodelled(c);')
        with self.assertRaisesRegex(ValueError,'unsupported'):
            audit(self.src)
        self.generate()
        (self.src/'blocks.cpp').write_text('')
        with self.assertRaisesRegex(ValueError,'mismatch'):
            audit(self.src)


if __name__ == '__main__':
    unittest.main()
