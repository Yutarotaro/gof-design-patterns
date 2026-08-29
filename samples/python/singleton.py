import threading

class Config:
    _instance = None
    _lock = threading.Lock()

    def __new__(cls):
        if cls._instance is None:            # double-checked locking
            with cls._lock:
                if cls._instance is None:
                    obj = super().__new__(cls)
                    obj.values = {"env": "prod"}
                    cls._instance = obj
        return cls._instance

print(Config() is Config())   # True

# ── Python なら普通はこれで足りる ──────────────────────
# config.py というモジュールを作り、そこに値を置くだけでよい。
# モジュールは初回 import 時に一度だけ評価され、以後は同じオブジェクトが返る。
#
#     # config.py
#     values = {"env": "prod"}
#
#     # 使う側
#     from config import values
