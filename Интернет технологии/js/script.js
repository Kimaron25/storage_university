console.log("JavaScript подключен");

let cities = ["Москва", "Сочи", "Казань", "Екатеринбург", "Владивосток"];

console.log("Исходный массив:", cities);

cities.push("Санкт-Петербург");
console.log("После добавления элемента:", cities);

let modifiedCities = cities.map(city => {
    if (city.length > 5) {
        return city.toUpperCase();
    }
    return city;
});

console.log("После преобразования:", modifiedCities);

let filteredAndModified = cities
    .filter(city => city.length > 5)  
    .map(city => city.toUpperCase());

console.log("Только длинные города в верхнем регистре:", filteredAndModified);

function checkSkillRating(){
    let ratingInput = document.getElementById('skillRating');
    let rating = parseInt(ratingInput.value);
    let resultElement = document.getElementById('ratingResult');

    if(isNaN(rating) || rating < 1 || rating > 10){
        resultElement.textContent = "Пожалуйста, введите число от 1 до 10";
        resultElement.className = "rating-result error";
        return;
    }

    if(rating > 7){
        resultElement.textContent = "Отлично! 🎉 Спасибо за высокую оценку!";
        resultElement.className = "rating-result excellent";
    } else {
        resultElement.textContent = "Можно лучше 💪 Буду стараться!";
        resultElement.className = "rating-result good";
    }
    console.log(`Рейтинг навыков: ${rating} - ${rating > 7 ? "Отлично" : "Можно лучше"}`);
}

const movie = {
  title: "Джентльмены",
  year: 2019,
  director: "Гай Ричи",
  mainActors: ["Мэттью Макконахи", "Чарли Ханнам", "Колин Фаррелл"],
  _rating: 7.8, 
  
  get rating() {
    return `⭐ ${this._rating}/10`;
  },
  
  set rating(value) {
    if (value >= 0 && value <= 10) {
      this._rating = value;
    } else {
      console.log("❌ Рейтинг должен быть от 0 до 10");
    }
  },
  
  get age() {
    return new Date().getFullYear() - this.year;
  },
  
  showInfo: function() {
    console.log("🎬 Фильм: " + this.title);
    console.log("📅 Год: " + this.year);
    console.log("🎬 Режиссер: " + this.director);
    console.log("⭐ Актеры: " + this.mainActors.join(", "));
    console.log("📊 " + this.rating);
    console.log("🎂 Возраст фильма: " + this.age + " лет");
  }
};

console.log("=== ПРОВЕРКА ГЕТТЕРОВ ===");
movie.showInfo();

console.log("\n=== ПРОВЕРКА СЕТТЕРА ===");
movie.rating = 8.5;
console.log("Новый рейтинг: " + movie.rating);

movie.rating = 15; 
console.log("Рейтинг после попытки установить 15: " + movie.rating);

function Film(title, year, director, rating) {
  this.title = title;
  this.year = year;
  this.director = director;
  this.rating = rating;
  this._status = "не просмотрен";
}

Object.defineProperty(Film.prototype, 'status', {
    get: function(){return this._status;},
    set: function(status){
        const allowedStatuses = ["не просмотрен", "в планах", "просмотрен", "любимый"];
        if (allowedStatuses.includes(status)) {
            this._status = status;
        } else {
            console.log("❌ Неверный статус. Допустимые: " + allowedStatuses.join(", "));
        }
    }
});

Film.prototype.getInfo = function() {
  return `🎬 "${this.title}" (${this.year}) - ${this.director} ⭐ ${this.rating}/10`;
};

const film1 = new Film("Джентльмены", 2019, "Гай Ричи", 7.8);
const film2 = new Film("Интерстеллар", 2014, "Кристофер Нолан", 8.6);
const film3 = new Film("Криминальное чтиво", 1994, "Квентин Тарантино", 8.9);

console.log("=== ИНФОРМАЦИЯ О ФИЛЬМАХ ===");
console.log(film1.getInfo());
console.log(film2.getInfo());
console.log(film3.getInfo());

console.log("\n=== ПРОВЕРКА СТАТУСОВ ===");
console.log("Статус film1: " + film1.status);
film1.status = "просмотрен";
console.log("Новый статус film1: " + film1.status);

film1.status = "неизвестный статус"; 
console.log("Статус после ошибки: " + film1.status);

console.log("\n=== ПРОВЕРКА НАСЛЕДОВАНИЯ ===");
console.log("film1 имеет метод getInfo: " + film1.hasOwnProperty('getInfo'));
console.log("Метод в прототипе: " + ('getInfo' in film1));

const filmMap = new Map();

filmMap.set("action", film1);
filmMap.set("sci-fi", film2);
filmMap.set("thriller", film3);

console.log("=== ВСЕ ФИЛЬМЫ В MAP ===");
console.log(`Всего фильмов: ${filmMap.size}\n`);

for (let [genre, film] of filmMap) {
  console.log(`Жанр: ${genre}`);
  console.log(film.getInfo());
  console.log("---");
}