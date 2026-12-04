# Invoice App (C++)

A small invoice program written in C++ with a simple web interface.

## What it is
The C++ program runs a tiny server on your own computer (localhost only).
You open it in the browser. The C++ code does the math (subtotal, discount, tax, total).

Features:
- Add and delete items (description, quantity, price)
- Discount % and tax %
- Arabic and English invoice (button at the top)
- Print the invoice (Print button, or save as PDF)

## How to compile and run (Linux / macOS / WSL)
    g++ -o invoice main.cpp
    ./invoice
Then open http://localhost:8080 in your browser.
To use another port: `./invoice 9000`

Keep the `public` folder next to the program (it has the page files).
Uses Linux sockets, so on Windows use WSL.

## Files
- main.cpp: the C++ server and the invoice math
- public/: index.html, style.css, app.js (the page)

---

# برنامج الفواتير (C++)

برنامج فواتير صغير مكتوب بلغة C++ مع واجهة بسيطة تفتح في المتصفح.

## ما هو
برنامج C++ يشغّل سيرفر صغير على جهازك فقط (localhost). تفتح الصفحة في المتصفح، وكود C++ يحسب المجموع والخصم والضريبة والإجمالي.

المميزات:
- إضافة وحذف بنود (الوصف، الكمية، السعر)
- نسبة الخصم ونسبة الضريبة
- فاتورة بالعربية والإنجليزية (زر في الأعلى)
- طباعة الفاتورة أو حفظها PDF

## طريقة التشغيل (Linux / macOS / WSL)
    g++ -o invoice main.cpp
    ./invoice
ثم افتح http://localhost:8080 في المتصفح.
لتغيير المنفذ: `./invoice 9000`

اترك مجلد `public` بجانب البرنامج. البرنامج يستخدم sockets الخاصة بلينكس، فعلى ويندوز استخدم WSL.
