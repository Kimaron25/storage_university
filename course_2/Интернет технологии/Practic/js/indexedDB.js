let db = null;

function initDB() {
    
    const request = indexedDB.open("notesDB", 1);

    
    request.onupgradeneeded = function (event) {
        const db = event.target.result;

        if (!db.objectStoreNames.contains("notes")) {
            
            db.createObjectStore("notes", { keyPath: "id" });
            console.log("Object store 'notes' создан");
        }
    };

    
    request.onsuccess = function (event) {
        db = event.target.result;
        console.log("База данных открыта успешно");

        
        const tx = db.transaction("notes", "readwrite");
        
        
        const store = tx.objectStore("notes");
        
        
        store.add({ id: 1, text: "Моя первая заметка" });

        tx.oncomplete = function() {
            console.log("Запись добавлена.");
            
            
            const readTx = db.transaction("notes", "readonly");
            const readStore = readTx.objectStore("notes");
            const cursorReq = readStore.openCursor();
            
            cursorReq.onsuccess = function(event) {
                const cursor = event.target.result;
                if (cursor) {
                    
                    console.log("Запись:", cursor.value);
                    
                    cursor.continue();
                } else {
                    console.log("Все записи прочитаны.");
                }
            };
        };
    };

    
    request.onerror = function () {
        
        console.log("Ошибка при открытии базы данных");
    };
}

function readAllNotes() {
    if (!db) {
        console.log("Сначала инициализируйте базу данных");
        return;
    }

    
    const readTx = db.transaction("notes", "readonly");
    const readStore = readTx.objectStore("notes");
    const cursorReq = readStore.openCursor();
    
    console.log("Чтение всех записей:");
    
    cursorReq.onsuccess = function(event) {
        const cursor = event.target.result;
        if (cursor) {
            console.log("Запись:", cursor.value);
            cursor.continue();
        } else {
            console.log("Все записи прочитаны.");
        }
    };
}