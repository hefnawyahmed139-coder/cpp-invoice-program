// The page sends the items to the C++ server (/calc) and shows what comes back.
var lang = "en";

var text = {
  en: {
    appTitle: "Invoice App", tInvoice: "INVOICE", tNo: "Invoice No:", tDate: "Date:",
    tFrom: "From", tTo: "Bill to", hNum: "#", hDesc: "Description", hQty: "Qty",
    hPrice: "Price", hTotal: "Total", tDisc: "Discount %", tTax: "Tax %",
    tSub: "Subtotal", tDiscRow: "Discount", tTaxRow: "Tax", tGrand: "Total",
    tThanks: "Thank you for your business.", addBtn: "+ Add item",
    printBtn: "Print invoice", langBtn: "العربية", itemWord: "Item"
  },
  ar: {
    appTitle: "برنامج الفواتير", tInvoice: "فاتورة", tNo: "رقم الفاتورة:", tDate: "التاريخ:",
    tFrom: "من", tTo: "فاتورة إلى", hNum: "#", hDesc: "الوصف", hQty: "الكمية",
    hPrice: "السعر", hTotal: "الإجمالي", tDisc: "الخصم %", tTax: "الضريبة %",
    tSub: "المجموع الفرعي", tDiscRow: "الخصم", tTaxRow: "الضريبة", tGrand: "الإجمالي النهائي",
    tThanks: "شكراً لتعاملكم معنا.", addBtn: "+ إضافة بند",
    printBtn: "طباعة الفاتورة", langBtn: "English", itemWord: "بند"
  }
};

function setLanguage() {
  var t = text[lang];
  for (var id in t) {
    var el = document.getElementById(id);
    if (el) el.textContent = t[id];
  }
  document.documentElement.lang = lang;
  document.documentElement.dir = (lang === "ar") ? "rtl" : "ltr";
}

function addRow(name, qty, price) {
  var tbody = document.querySelector("#items tbody");
  var tr = document.createElement("tr");
  tr.innerHTML =
    '<td class="n"></td>' +
    '<td><input class="name"></td>' +
    '<td class="q"><input class="qty" type="number" min="0"></td>' +
    '<td class="p"><input class="price" type="number" min="0" step="0.01"></td>' +
    '<td class="t">0.00</td>' +
    '<td class="noprint"><button class="del">x</button></td>';
  tr.querySelector(".name").value = name;
  tr.querySelector(".qty").value = qty;
  tr.querySelector(".price").value = price;
  tr.querySelector(".del").onclick = function () { tr.remove(); recalc(); };
  tr.addEventListener("input", recalc);
  tbody.appendChild(tr);
  recalc();
}

function recalc() {
  var rows = document.querySelectorAll("#items tbody tr");
  var body = (document.getElementById("discount").value || 0) + " " +
             (document.getElementById("tax").value || 0) + "\n";
  for (var i = 0; i < rows.length; i++) {
    rows[i].querySelector(".n").textContent = i + 1;
    var q = rows[i].querySelector(".qty").value || 0;
    var p = rows[i].querySelector(".price").value || 0;
    body += q + "|" + p + "|" + rows[i].querySelector(".name").value + "\n";
  }
  fetch("/calc", { method: "POST", body: body })
    .then(function (r) { return r.text(); })
    .then(function (txt) {
      var v = txt.split("\n");
      document.getElementById("vSub").textContent = v[0];
      document.getElementById("vDisc").textContent = "- " + v[1];
      document.getElementById("vTax").textContent = v[2];
      document.getElementById("vTotal").textContent = v[3];
      for (var i = 0; i < rows.length; i++) {
        rows[i].querySelector(".t").textContent = v[4 + i];
      }
    });
}

document.getElementById("addBtn").onclick = function () { addRow("", 1, 0); };
document.getElementById("printBtn").onclick = function () { window.print(); };
document.getElementById("langBtn").onclick = function () {
  lang = (lang === "en") ? "ar" : "en";
  setLanguage();
};
document.getElementById("discount").oninput = recalc;
document.getElementById("tax").oninput = recalc;
document.getElementById("invDate").value = new Date().toISOString().slice(0, 10);

addRow("Web design service", 1, 500);
addRow("Hosting (12 months)", 12, 15);
addRow("Logo design", 2, 80);
if (location.hash == "#ar") lang = "ar";
setLanguage();
