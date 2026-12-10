from pathlib import Path
from materialize_actual import emit
O=Path(__file__).resolve().parent
names=['700006ecd0', '700006fe50', '70000887c0', '70000884f0', '700008ace0', '70002e8ad0', '70002f3a50', '700008ad70', '7000088be0', '700008ad30', '70002e8af0', '700008a870', '70002e8ae0', '70002e8b00', '70002e8b20'];bodies=""
emit(O,names)
