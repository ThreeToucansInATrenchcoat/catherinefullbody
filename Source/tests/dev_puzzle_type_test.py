"""Exercise F8 puzzle-type selection and request isolation without launching a game."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
DEV = ROOT / 'Source/imports/base/dev-start'
for header in ('dev_loader_api.h', 'dev_loader_native.h'):
    assert (DEV / 'include' / header).read_text() == (DEV / 'generated/include' / header).read_text(), header

HARNESS = r"""
#include "dev_level_overlay.h"
#include "dev_checkpoint_pack.h"
#include "entry-descriptors.h"
#include "puzzle_recipe_host.h"
#include <cassert>

static unsigned actions;
static unsigned closes;
extern "C" {
int catherine_dev_save_isolate_movie() { return 0; }
int catherine_dev_save_begin_record(const char*, unsigned, unsigned char*) { return 0; }
int catherine_dev_checkpoint_materialize(const char*, const char*, const char*, char*, uint32_t) { return 0; }
void catherine_dev_checkpoint_release() {}
const char* catherine_dev_checkpoint_error() { return ""; }
void catherine_dev_puzzle_cancel() {}
void catherine_dev_puzzle_poll() {}
int catherine_dev_overlay_visible() { return 1; }
unsigned catherine_dev_overlay_generation() { return 1; }
void catherine_dev_overlay_close() { ++closes; }
unsigned catherine_dev_overlay_actions() { return actions; }
unsigned catherine_dev_overlay_character() { return 0; }
int catherine_dev_overlay_mouse(unsigned) { return 0; }
}

static void press(unsigned code) {
    actions=code;
    dev_level_picker::input();
    actions=0;
}
static CatherineDevLoadStatus current() {
    CatherineDevLoadStatus status{};
    catherine_dev_loader_status(&status);
    return status;
}
static CatherineDevLoadRequest request(uint32_t id) {
    CatherineDevLoadRequest r{};
    r.version=CATHERINE_DEV_LOADER_VERSION;
    r.target_id=id;
    r.difficulty=r.route=-1;
    return r;
}
int main() {
    using namespace dev_level_picker;
    catalog();
    assert(!model.entries.empty());
    model.query="10201";
    search_changed();
    assert(target() && target()->id==10201);
    assert(enabled(PuzzleType) && model.puzzle_type==CATHERINE_DEV_TYPE_KEEP);
    model.focus=Difficulty;
    press(8);   // Move right to Puzzle Type
    assert(model.focus==PuzzleType);
    press(16);  // Open, choose Remix, and confirm
    press(2);
    press(2);
    press(16);
    assert(model.puzzle_type==CATHERINE_DEV_TYPE_REMIX && model.popup==Results);
    model.difficulty=1;
    load();
    auto first=current();
    assert(closes==1 && first.busy && first.target_id==10201);
    assert(catherine_dev_loader_puzzle_type(first.request_id)==CATHERINE_DEV_TYPE_REMIX);
    int32_t difficulty=-1;
    assert(catherine_dev_loader_difficulty(&difficulty) && difficulty==0);

    // A queued choice should not change the active recipe. Invalid overrides
    // must not replace the pending request, even while another map is loading.
    auto next=request(10202);
    next.reserved[2]=CATHERINE_DEV_TYPE_CLASSIC;
    assert(catherine_dev_loader_request(&next));
    assert(catherine_dev_loader_puzzle_type(first.request_id)==CATHERINE_DEV_TYPE_REMIX);
    auto invalid=next;
    invalid.reserved[2]=3;
    assert(!catherine_dev_loader_request(&invalid));
    invalid=next;
    invalid.reserved[3]=1;
    assert(!catherine_dev_loader_request(&invalid));
    assert(catherine_dev_loader_adopt_next());
    auto second=current();
    assert(second.busy && second.request_id!=first.request_id && second.target_id==10202);
    assert(catherine_dev_loader_puzzle_type(first.request_id)==-1);
    assert(catherine_dev_loader_puzzle_type(second.request_id)==CATHERINE_DEV_TYPE_CLASSIC);
    catherine_dev_loader_finish_request(first.request_id,0,"stale");
    assert(current().busy);
    catherine_dev_loader_finish_request(second.request_id,0,"done");
    assert(!current().busy && catherine_dev_loader_puzzle_type(second.request_id)==-1);

    // Old callers and the default Checkpoint option preserve the saved type.
    auto legacy=request(10201);
    assert(catherine_dev_loader_request(&legacy));
    assert(catherine_dev_loader_puzzle_type(current().request_id)==CATHERINE_DEV_TYPE_KEEP);
    catherine_dev_loader_finish(0,"done");

    unsigned floors=0,other=0;
    for (const auto& e:model.entries) {
        const auto& t=e.target;
        assert(t.id!=5000); // alias of 10501
        auto r=request(t.id);
        r.reserved[2]=CATHERINE_DEV_TYPE_REMIX;
        if (t.kind==CATHERINE_DEV_PUZZLE && (t.capabilities&CATHERINE_DEV_CAN_STAGE_RECIPE)) {
            assert(catherine_dev_loader_request(&r));
            assert(catherine_dev_loader_puzzle_type(current().request_id)==CATHERINE_DEV_TYPE_REMIX);
            catherine_dev_loader_finish(0,"done");
            ++floors;
        } else {
            assert(!catherine_dev_loader_request(&r));
            ++other;
        }
    }
    assert(floors>=33 && other>0);

    // Both Western day 9 scripts must resolve each individual floor.
    for (unsigned floor=1; floor<=6; ++floor) {
        const auto* canonical=catherine_dev_puzzle_first_profile(10900+floor);
        assert(canonical && canonical->stage==9 && canonical->floor==floor);
        unsigned matched=0;
        for (const auto& entry:catherine_dev_puzzle_entry_profiles) {
            if (entry.recipe!=canonical->recipe) continue;
            if (entry.fnv==0x16eb69cb84d74720ull) matched|=1;      // Base game
            else if (entry.fnv==0x9bd37dd542581ec8ull) matched|=2; // Updated
            else continue;
            assert(entry.stage==9 && entry.floor==floor && entry.time==canonical->time);
            assert(entry.entry==canonical->entry && entry.comm==entry.entry+3 && entry.ret==entry.entry+4);
            assert(entry.size==entry.declared+240 && entry.code+4*entry.words<=entry.size);
        }
        assert(matched==3);
    }

    model.query="5001";
    search_changed();
    assert(target() && target()->id==5001 && !enabled(PuzzleType));
    assert(model.puzzle_type==CATHERINE_DEV_TYPE_REMIX);
    load();
    assert(current().busy && current().target_id==5001);
    assert(catherine_dev_loader_puzzle_type(current().request_id)==CATHERINE_DEV_TYPE_KEEP);
    catherine_dev_loader_finish(0,"done");
    std::printf("PASS - %u story floors, %u other destinations\n",floors,other);
}
"""

manifest = json.loads((ROOT / 'Source/build-manifest.json').read_text())
cxx = manifest['linker'] if sys.platform == 'win32' else 'clang++'
with tempfile.TemporaryDirectory(prefix='dev-puzzle-type-') as temp:
    src = Path(temp) / 'picker.cpp'
    exe = src.with_suffix('.exe' if sys.platform == 'win32' else '')
    src.write_text(HARNESS, encoding='utf-8')
    subprocess.run([cxx, '-std=c++20', '-I', str(DEV / 'generated/include'), '-I', str(DEV / 'runtime'),
                    str(src), str(DEV / 'runtime/dev_loader_core.cpp'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], cwd=temp, check=True)
