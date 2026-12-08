"""Decode actual C++ observer bytes and retain compatibility with fixed V1 images."""
from pathlib import Path
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'Source/tools'))
from native_motion_model_probe import read_records, read_resources

out = ROOT/'Build/native-motion/policy-test'
wire = out/'model-resource-wire.bin'
subprocess.run([str(out/'policy.exe'), 'model-resource', str(wire)], check=True)
raw = wire.read_bytes()
models, resources = struct.unpack_from('<2Q', raw)
model_bytes = raw[16:16+112*models]
resource_bytes = raw[16+112*models:]
assert len(resource_bytes) == 296*resources


class Probe:
    def __init__(self, version):
        self.version = version
        self.model_bytes = model_bytes if version == 2 else b''.join(
            model_bytes[i:i+104] for i in range(0, len(model_bytes), 112))

    def value(self, name, fmt='<Q'):
        if name == 'qa_native_model_record_stride':
            if self.version == 1:
                raise StopIteration(name)
            return 112
        return dict(qa_native_model_sequence=2, qa_native_model_count=models,
                    qa_native_model_resource_sequence=2,
                    qa_native_model_resource_count=resources)[name]

    def symbol(self, name):
        return dict(qa_native_model_records=0x100000,
                    qa_native_model_resources=0x200000)[name]

    def read(self, address, size):
        data, at = (self.model_bytes, address-0x100000) if address < 0x200000 else (resource_bytes, address-0x200000)
        assert 0 <= at and at+size <= len(data)
        return data[at:at+size]


p = Probe(2)
records = read_records(p, 0)
identities = read_resources(p, 0)
assert records['missed'] == identities['missed'] == 0
assert len(records['records']) == models and len(identities['records']) == resources
bound = {r['serial']: r for r in identities['records'] if r['kind'] == 3 and r['serial']}
named = [r for r in records['records'] if r['resource_serial']]
assert named
assert all(bound[r['resource_serial']]['model'] == r['model'] for r in named)
assert {bound[r['resource_serial']]['path'] for r in named} == {
    'model/event/first.GMD', 'model/event/second.GMD'}
old = Probe(1)
old_records = read_records(old, 0)
assert all(r['resource_serial'] == 0 for r in old_records['records'])
assert [r['position'] for r in records['records']] == [r['position'] for r in old_records['records']]
assert read_resources(old, 0)['records'] == []
print('PASS: real C++ model/resource bytes decode correctly; V1 fixed images remain readable.')
