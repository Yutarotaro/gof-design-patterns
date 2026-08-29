from abc import ABC, abstractmethod

class Handler(ABC):
    def __init__(self):
        self._next: "Handler | None" = None

    def then(self, nxt: "Handler") -> "Handler":
        self._next = nxt
        return nxt                     # 連結しやすいよう次を返す

    def handle(self, req: dict) -> str:
        result = self.try_handle(req)
        if result is not None:
            return result
        if self._next is None:
            return "誰も処理できなかった"
        return self._next.handle(req)

    @abstractmethod
    def try_handle(self, req: dict) -> str | None: ...

class AuthHandler(Handler):
    def try_handle(self, req):
        return "401 未認証" if not req.get("user") else None

class RateLimitHandler(Handler):
    def try_handle(self, req):
        return "429 too many requests" if req.get("hits", 0) > 100 else None

class AppHandler(Handler):
    def try_handle(self, req):
        return f"200 OK for {req['user']}"

chain = AuthHandler()
chain.then(RateLimitHandler()).then(AppHandler())

print(chain.handle({"user": None}))              # 401 未認証
print(chain.handle({"user": "yu", "hits": 5}))   # 200 OK for yu
