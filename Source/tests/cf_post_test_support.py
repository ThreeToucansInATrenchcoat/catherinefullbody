from pathlib import Path
import hashlib
BEFORE="32528a959ac13336fe779c6b124305b061a572d591f2473ed0051d3ed532b337"
AFTER="f3a7219ca0f93f43aa602c554457e20842569386ce3aeed4fbb7b5263cb2f7a7"
PARTS=(" uint64_t post_token=0;","post_token=qa_cf_post_begin(c->x[20],c->x[21],model_caller); "," qa_cf_post_complete(c,c->x[20],c->x[21],model_caller,post_token);")
def strip_cf_post(text):
 # The timing harness uses original callback offsets. Verify the exact
 # localised version before restoring the three original text pointers.
 if text.startswith("void f_70000d05c0(") and "catherine_confessional_text" in text:
  assert hashlib.sha256(text.encode()).hexdigest()=="e3f0804a1492be4fecf436791c55c030cbf76bef6f077d02f470fcb914b2ce03", "Unreviewed confessional text routing"
  text=text.replace("    uint32_t qa_cell;\n","").replace("    qa_cell = (uint32_t)x9;\n","")
  text=text.replace("catherine_confessional_text(x8 + x9, qa_cell)","(uint64_t)(x8 + x9)")
 if not any(t in text for t in ("qa_cf_post_","post_token")):return text
 digest=hashlib.sha256(text.encode()).hexdigest()
 assert digest==AFTER,("Unreviewed CFpost callback",digest)
 for extra in PARTS:
  assert text.count(extra)==1
  text=text.replace(extra,"")
 assert hashlib.sha256(text.encode()).hexdigest()==BEFORE
 return text
