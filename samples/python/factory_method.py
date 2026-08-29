from abc import ABC, abstractmethod

class Document(ABC):
    @abstractmethod
    def render(self) -> str: ...

class PdfDocument(Document):
    def render(self): return "%PDF-1.7 ..."

class HtmlDocument(Document):
    def render(self): return "<html>...</html>"

class Exporter(ABC):
    @abstractmethod
    def create_document(self) -> Document:   # これがファクトリメソッド
        ...

    def export(self, path: str) -> str:      # 流れは親が固定する
        doc = self.create_document()
        body = doc.render()
        return f"wrote {len(body)} bytes to {path}"

class PdfExporter(Exporter):
    def create_document(self): return PdfDocument()

class HtmlExporter(Exporter):
    def create_document(self): return HtmlDocument()

print(PdfExporter().export("report.pdf"))
print(HtmlExporter().export("report.html"))
