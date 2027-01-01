"""Recover genuine campaign medals and retain unlocks through native rereads."""
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
RUNTIME = ROOT / "Source/imports/base/dev-start/runtime"
HARNESS = r'''
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
static void domain_reply(uint32_t *m, unsigned r, uint64_t v, unsigned s, unsigned c, unsigned h) {}
unsigned catherine_legacy_intro_flags(void) { return 0; }
#include "save_fs.inc"
static unsigned char disk[SAVE_SIZE], before[SAVE_SIZE], source[PROGRESS_SIZE], stale[PROGRESS_SIZE];
static void slot(unsigned index) {
    unsigned char *s=disk+index*CATHERINE_SLOT_SIZE;
    s[0]=index;s[1]=1;uint32_t v=0x10300;memcpy(s+0x3674,&v,4);
}
static void medal(unsigned index,unsigned row,unsigned stage,unsigned value) {
    disk[index*CATHERINE_SLOT_SIZE+0x398+row*0x488+stage*0x74+6]=value;
}
static void write_disk(void) {
    FILE *f=fopen("save.dat","wb");assert(f);
    assert(fwrite(disk,1,sizeof disk,f)==sizeof disk);assert(!fclose(f));
}
static void read_disk(void) {
    FILE *f=fopen("save.dat","rb");assert(f);
    assert(fread(disk,1,sizeof disk,f)==sizeof disk);assert(!fclose(f));
}
static void rules(void) {
    slot(0);slot(19);slot(3);
    medal(0,1,0,3);medal(19,0,1,3);medal(19,1,2,3);
    medal(3,0,0,3); // Hard and Normal results for night one count once.
    medal(3,2,5,3); // Easy gold restores its medal, not Babel eligibility.
    slot(4);disk[4*CATHERINE_SLOT_SIZE+0x3674]=255;
    medal(4,1,3,3);medal(4,1,4,3); // Invalid native version is rejected.
    slot(5);disk[5*CATHERINE_SLOT_SIZE]=4;medal(5,1,3,3);
    slot(6);disk[6*CATHERINE_SLOT_SIZE+1]=0;medal(6,1,4,3);
    medal(0,1,4,255); // An invalid medal cannot unlock anything.
    memcpy(before,disk,sizeof disk);
    assert(catherine_unlocks_scan(source,disk,sizeof disk)==3);
    assert((source[0]&15)==3);
    assert(source[CATHERINE_MEDALS+2*13+6]==3);
    assert(!memcmp(before,disk,sizeof disk));
    memset(source,0,sizeof source);
    assert(!catherine_unlocks_scan(source,disk,sizeof disk-1));
    assert(!source[0]);
    memset(disk,0,sizeof disk);slot(0);
    medal(0,0,0,3);medal(0,3,1,3);medal(0,3,2,3);
    catherine_unlocks_scan(source,disk,sizeof disk);
    assert((source[0]&15)==1); // Do not combine Classic and Remix totals.
    static const unsigned expected[]={0,1,1,3,3,7,7,7,7,7,15};
    for(unsigned count=0;count<=10;++count) {
        memset(source,0,sizeof source);
        for(unsigned stage=1;stage<=count;++stage)
            source[CATHERINE_MEDALS+stage]=3;
        catherine_unlocks_from_medals(source);assert((source[0]&15)==expected[count]);
    }
    memset(source,0,sizeof source);source[10]=1; // Authored ending record.
    catherine_unlocks_from_medals(source);
    assert((source[0]&8)&&(source[9]&0x80));
    // Medal recovery must leave notifications pending until they are dismissed.
    assert(!source[6] && !source[7]);
    memset(source,0,sizeof source);memset(stale,0,sizeof stale);
    stale[6]=255;stale[7]=255;source[6]=1;source[7]=0x40;
    catherine_unlocks_keep_earned(source,stale);
    assert(source[6]==0x81 && source[7]==0x43); // Only 0x937..0x939 are permanent notices.
    puts("Passed slot validity, medal rules, deduplication, styles, endings and notice masks");
}
int main(int argc,char **argv) {
    if(!strcmp(argv[1],"rules")){
        rules();
        TrophyProgress progress[TROPHY_COUNT];
        assert(TROPHY_COUNT==56);
        memset(source,0,sizeof source);
        source[11]=0xe0;
        source[CATHERINE_MEDALS+1]=255;
        trophy_evaluate(progress,source);
        assert(!progress[0].current && !progress[18].current);
        source[CATHERINE_MEDALS+27]=3; // Easy
        trophy_evaluate(progress,source);
        assert(progress[1].current && !progress[49].current);
        for(int i=1;i<=10;++i){
            source[CATHERINE_MEDALS+i+(i%2)*39]=3;
            source[CATHERINE_MEDALS+i+13+(i%2)*39]=3;
        }
        trophy_evaluate(progress,source);
        assert(progress[49].current && progress[50].current==5);
        assert(progress[51].current==21);
        source[10]=source[11]=255;
        for(int row=0;row<6;++row)memset(source+CATHERINE_MEDALS+13*row+1,3,10);
        trophy_evaluate(progress,source);
        assert(progress[18].current==13 && progress[50].current==10);
        assert(progress[51].current==60 && progress[0].current==21 && progress[0].goal==55);
        assert(!catherine_trophy_owned(0));
        catherine_trophy_award(0);
        catherine_trophy_award(56);
        assert(!catherine_trophy_owned(0) && !catherine_trophy_owned(56));
        for(unsigned i=1;i<56;++i) {
            assert(!catherine_trophy_owned(i) && !catherine_trophy_owned(0));
            catherine_trophy_award(i);
            catherine_trophy_award(i);
            assert(catherine_trophy_owned(i));
        }
        assert(catherine_trophy_owned(0) && trophy_notices==TROPHY_ALL);
        const char *title,*tier;
        assert(catherine_trophy_notice(&title,&tier) && !strcmp(title,trophies[1].name));
        assert(catherine_trophy_notice(&title,&tier) && !strcmp(title,trophies[1].name));
        char tiny[32];
        assert(!trophy_report(tiny,sizeof tiny,progress));
        return 0;
    }
    if(!strcmp(argv[1],"complete") || !strcmp(argv[1],"verify")){
        assert(trophy_load());
        if(!strcmp(argv[1],"complete")){
            for(unsigned i=1;i<56;++i)catherine_trophy_award(i);
            trophy_refresh();
        }else{
            assert(!trophy_notices);
            for(unsigned i=0;i<56;++i)assert(catherine_trophy_owned(i));
        }
        return 0;
    }
    if(!strcmp(argv[1],"damaged")){
        catherine_trophy_award(1);
        trophy_refresh();
        assert(!trophy_loaded);
        return 0;
    }
    if(!strcmp(argv[1],"restart")){
        assert(trophy_load() && catherine_trophy_owned(6) && catherine_trophy_owned(35));
        assert(!trophy_notices);
        catherine_trophy_award(35);
        assert(!trophy_notices);
        return 0;
    }
    catherine_trophy_award(35);
    slot(0);slot(19);medal(0,1,0,3);medal(19,0,1,3);medal(19,1,2,3);
    disk[PROGRESS_OFFSET+0x20]=0x10;
    memcpy(before,disk,sizeof disk);write_disk();
    if(!strcmp(argv[1],"dev")) {
        dev_save_active=1;catherine_progress_loaded(source);
        assert(!progress_owner);assert(!source[0]);return 0;
    }
    memcpy(source,disk+PROGRESS_OFFSET,sizeof source);
    // Startup can overlap a native handle. Recovery must wait and retry.
    save_files[0].handle=CreateFileA("save.dat",GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
    assert(save_files[0].handle!=INVALID_HANDLE_VALUE);
    catherine_progress_loaded(source);assert(progress_scan_pending&&!source[0]);
    CloseHandle(save_files[0].handle);save_files[0].handle=NULL;
    HANDLE held=CreateFileA("save.dat",GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL);
    assert(held!=INVALID_HANDLE_VALUE);
    catherine_progress_frame(source);
    assert(!progress_scan_pending&&(source[0]&15)==3&&progress_dirty);
    read_disk();assert(!memcmp(before,disk,sizeof disk));
    source[10]=2; // Earn a new ending, then sample while replacement is blocked.
    catherine_progress_frame(source);assert((source[9]&0x80)&&(source[0]&8));
    memset(source,0,sizeof source);catherine_progress_frame(source);
    assert((source[0]&15)==11&&(source[9]&0x80)&&source[10]==2);
    catherine_progress_after_read(stale);
    assert((stale[0]&15)==11&&(stale[9]&0x80)&&stale[10]==2);
    source[0x2f4-8]=7; // A PC settings preview must not leak into the save.
    catherine_progress_prepare(stale);
    assert(!stale[0x2f4-8]);
    CloseHandle(held);
    // Dismissing the three Babel notices persists once, including after an
    // older native system reread. Newly earned notices were not suppressed.
    assert(!source[6] && !source[7]);
    source[6]|=0x80;source[7]|=3;
    catherine_progress_frame(source);catherine_progress_prepare(NULL);read_disk();
    assert((disk[PROGRESS_OFFSET+6]&0x80) && (disk[PROGRESS_OFFSET+7]&3)==3);
    memset(stale,0,sizeof stale);catherine_progress_after_read(stale);
    assert((stale[6]&0x80) && (stale[7]&3)==3);
    source[6]=0;source[7]=0;catherine_progress_frame(source);
    assert((source[6]&0x80) && (source[7]&3)==3);
    catherine_freeze_saves();read_disk();
    assert(!memcmp(before,disk,PROGRESS_OFFSET));
    assert(!memcmp(before+PROGRESS_OFFSET+PROGRESS_SIZE,disk+PROGRESS_OFFSET+PROGRESS_SIZE,
                   SAVE_SIZE-PROGRESS_OFFSET-PROGRESS_SIZE));
    assert((disk[PROGRESS_OFFSET]&15)==11&&disk[PROGRESS_OFFSET+10]==2);
    assert(!disk[PROGRESS_OFFSET+0x2f4-8]);
    // Permanent evidence survives on disk for the next process to read.
    memset(source,0,sizeof source);memcpy(source,disk+PROGRESS_OFFSET,sizeof source);
    assert(source[CATHERINE_MEDALS+2]==3&&source[CATHERINE_MEDALS+13+3]==3);
    puts("Passed startup retry, blocked commit, older reread, notices, close and save isolation");
    return 0;
}
'''


def main():
    with tempfile.TemporaryDirectory(prefix="catherine-unlocks-") as temp:
        folder = Path(temp)
        source = folder / "check.c"
        source.write_text(HARNESS, encoding="utf-8")
        exe = folder / "check.exe"
        subprocess.run([shutil.which("clang") or "clang", "-D_CRT_SECURE_NO_WARNINGS",
                        "-I", str(RUNTIME), "-O2", str(source), "-o", str(exe)], check=True)
        for mode in ("rules", "dev", "store", "restart"):
            subprocess.run([exe, mode], cwd=folder, check=True, timeout=10)
            assert not list(folder.glob("save.dat.progress-*.tmp"))
            report = folder / "catherine-achievements.html"
            assert not list(folder.glob("catherine-achievements-*.tmp"))
            if mode in ("rules", "dev"):
                assert not (folder / "catherine-achievements.dat").exists()
                assert not report.exists()
            else:
                html = report.read_text()
                assert html.count("<article ") == 56 and html.count("<details>") == 25
                assert "4 of 56 earned" in html and "1 / 13" in html
                for tier,count in (("Platinum",1),("Gold",2),("Silver",5),("Bronze",48)):
                    assert html.count(f"<small class={tier}>") == count
        for mode in ("complete", "verify"):
            subprocess.run([exe, mode], cwd=folder, check=True, timeout=10)
        ledger = folder / "catherine-achievements.dat"
        ledger.write_bytes(b"truncated")
        subprocess.run([exe, "damaged"], cwd=folder, check=True, timeout=10)
        assert ledger.read_bytes() == b"truncated"
        print("Passed persistent unlock recovery and achievement ledger checks")


if __name__ == "__main__":
    main()
