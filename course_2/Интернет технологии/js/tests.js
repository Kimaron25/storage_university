
mocha.setup('bdd');
const expect = chai.expect;

describe('Тесты для визитки Арона', function() {
    
    describe('Функция оценки навыков', function() {
        it('должна правильно обрабатывать высокие оценки (>7)', function() {
            
            const mockInput = { value: '8' };
            const mockResult = { 
                textContent: '', 
                className: '' 
            };
            
            
            const originalGetElementById = document.getElementById;
            
            
            document.getElementById = function(id) {
                if (id === 'skillRating') return mockInput;
                if (id === 'ratingResult') return mockResult;
                return null;
            };
            
            
            checkSkillRating();
            
            
            expect(mockResult.textContent).to.include('Отлично');
            expect(mockResult.className).to.include('excellent');
            
            
            document.getElementById = originalGetElementById;
        });
        
        it('должна правильно обрабатывать низкие оценки (<=7)', function() {
            const mockInput = { value: '5' };
            const mockResult = { 
                textContent: '', 
                className: '' 
            };
            
            const originalGetElementById = document.getElementById;
            
            document.getElementById = function(id) {
                if (id === 'skillRating') return mockInput;
                if (id === 'ratingResult') return mockResult;
                return null;
            };
            
            checkSkillRating();
            
            expect(mockResult.textContent).to.include('Можно лучше');
            expect(mockResult.className).to.include('good');
            
            document.getElementById = originalGetElementById;
        });
    });
    
    describe('Объект Film', function() {
        it('должен создаваться с правильными свойствами', function() {
            const testFilm = new Film("Тестовый фильм", 2020, "Тестовый режиссер", 8);
            
            expect(testFilm.title).to.equal("Тестовый фильм");
            expect(testFilm.year).to.equal(2020);
            expect(testFilm.director).to.equal("Тестовый режиссер");
            expect(testFilm.rating).to.equal(8);
            expect(testFilm.status).to.equal("не просмотрен");
        });
        
        it('должен правильно работать с геттером/сеттером статуса', function() {
            const testFilm = new Film("Тестовый фильм", 2020, "Тестовый режиссер", 8);
            
            
            expect(testFilm.status).to.equal("не просмотрен");
            
            
            testFilm.status = "просмотрен";
            expect(testFilm.status).to.equal("просмотрен");
        });
    });
    
    describe('Работа с массивами', function() {
    it('должна правильно фильтровать и преобразовывать города', function() {
        
        const testCities = ["Сочи", "Екатеринбург", "Владивосток"];
        
        const result = testCities
            .filter(city => city.length > 5)
            .map(city => city.toUpperCase());
        
        expect(result).to.have.length(2);
        expect(result).to.include("ЕКАТЕРИНБУРГ");
        expect(result).to.include("ВЛАДИВОСТОК");
        expect(result).to.not.include("СОЧИ");
    });
});
});

mocha.run();