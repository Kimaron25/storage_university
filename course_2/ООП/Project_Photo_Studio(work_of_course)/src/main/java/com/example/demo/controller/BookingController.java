package com.example.demo.controller;

import org.springframework.transaction.annotation.Transactional;
import com.example.demo.model.Booking;
import com.example.demo.model.PhotoZone;
import com.example.demo.repository.BookingRepository;
import com.example.demo.repository.PhotoZoneRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.format.annotation.DateTimeFormat;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.time.LocalDate;
import java.time.LocalTime;
import java.time.LocalDateTime;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;
import java.util.ArrayList;

@RestController
@RequestMapping("/api/bookings")
@CrossOrigin(origins = {"http://localhost:63342", "http://localhost:8080"})
public class BookingController {

    @Autowired
    private BookingRepository bookingRepository;

    @Autowired
    private PhotoZoneRepository photoZoneRepository;

    // Создать новое бронирование
    @PostMapping
    public ResponseEntity<?> createBooking(@RequestBody BookingRequest request) {
        try {
            // Найти фотозону
            PhotoZone zone = photoZoneRepository.findById(request.getZoneId())
                    .orElseThrow(() -> new RuntimeException("Фотозона не найдена с ID: " + request.getZoneId()));

            // Преобразовать строку времени в LocalTime
            LocalTime bookingTime;
            try {
                // Если время пришло без секунд (например, "16:00"), добавляем секунды
                String timeStr = request.getBookingTime();
                if (timeStr != null && timeStr.length() == 5) { // "HH:mm"
                    timeStr = timeStr + ":00";
                }
                bookingTime = LocalTime.parse(timeStr);
            } catch (Exception e) {
                throw new RuntimeException("Неверный формат времени. Используйте формат HH:mm, например: 10:00, 14:30");
            }

            // Проверить доступность времени
            boolean isBooked = bookingRepository.isZoneBooked(
                    request.getZoneId(),
                    request.getBookingDate(),
                    bookingTime
            );

            if (isBooked) {
                Map<String, Object> errorResponse = new HashMap<>();
                errorResponse.put("error", true);
                errorResponse.put("message", "Фотозона уже забронирована на это время");
                return ResponseEntity.badRequest().body(errorResponse);
            }

            // Создать бронирование
            Booking booking = new Booking();
            booking.setZone(zone);
            booking.setClientName(request.getClientName());
            booking.setClientPhone(request.getClientPhone());
            booking.setBookingDate(request.getBookingDate());
            booking.setBookingTime(bookingTime);
            booking.setDurationHours(request.getDuration());
            booking.setNotes(request.getNotes());

            Booking savedBooking = bookingRepository.save(booking);

            // Вернуть ответ с деталями
            Map<String, Object> response = new HashMap<>();
            response.put("success", true);
            response.put("message", "Бронирование успешно создано");
            response.put("booking", savedBooking);
            response.put("zoneName", zone.getName());
            response.put("totalPrice", savedBooking.getTotalPrice());

            return ResponseEntity.status(HttpStatus.CREATED).body(response);

        } catch (Exception e) {
            Map<String, Object> errorResponse = new HashMap<>();
            errorResponse.put("error", true);
            errorResponse.put("message", "Ошибка при создании бронирования: " + e.getMessage());
            return ResponseEntity.badRequest().body(errorResponse);
        }
    }

    // Получить все бронирования
    @GetMapping
    public List<Booking> getAllBookings() {
        return bookingRepository.findAll();
    }

    // Получить все бронирования с деталями фотозон (ИСПРАВЛЕННЫЙ МЕТОД)
    @GetMapping("/with-zones")
    @Transactional(readOnly = true)
    public ResponseEntity<?> getAllBookingsWithZoneInfo() {
        try {
            System.out.println("Запрос /with-zones получен");
            
            // Используем метод с JOIN FETCH
            List<Booking> bookings = bookingRepository.findAllWithZone();
            System.out.println("Найдено бронирований: " + bookings.size());

            List<Map<String, Object>> result = new ArrayList<>();

            for (Booking booking : bookings) {
                Map<String, Object> map = new HashMap<>();
                map.put("id", booking.getId());
                map.put("clientName", booking.getClientName());
                map.put("clientPhone", booking.getClientPhone());
                map.put("bookingDate", booking.getBookingDate());
                map.put("bookingTime", booking.getBookingTime());
                map.put("durationHours", booking.getDurationHours());
                map.put("totalPrice", booking.getTotalPrice());
                map.put("createdAt", booking.getCreatedAt());
                map.put("notes", booking.getNotes());

                // Теперь зона будет загружена благодаря JOIN FETCH
                PhotoZone zone = booking.getZone();
                if (zone != null) {
                    map.put("zoneId", zone.getId());
                    map.put("zoneName", zone.getName());
                    map.put("zoneLocation", zone.getLocation());
                    map.put("zonePricePerHour", zone.getPricePerHour());
                    map.put("zoneDescription", zone.getDescription());
                } else {
                    map.put("zoneId", null);
                    map.put("zoneName", "Не указано");
                }

                result.add(map);
            }

            System.out.println("Успешно создано записей: " + result.size());
            return ResponseEntity.ok(result);

        } catch (Exception e) {
            System.err.println("Критическая ошибка в /with-zones: " + e.getMessage());
            e.printStackTrace();
            
            Map<String, Object> errorResponse = new HashMap<>();
            errorResponse.put("error", true);
            errorResponse.put("message", "Ошибка получения бронирований: " + e.getMessage());
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(errorResponse);
        }
    }

    // Получить бронирование по ID
    @GetMapping("/{id}")
    public ResponseEntity<?> getBookingById(@PathVariable Long id) {
        return bookingRepository.findById(id)
                .map(ResponseEntity::ok)
                .orElse(ResponseEntity.notFound().build());
    }

    // Получить бронирования для конкретной фотозоны
    @GetMapping("/zone/{zoneId}")
    public List<Booking> getBookingsByZone(@PathVariable Long zoneId) {
        return bookingRepository.findByZoneId(zoneId);
    }

    // Получить бронирования по дате
    @GetMapping("/date/{date}")
    public List<Booking> getBookingsByDate(@PathVariable @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate date) {
        return bookingRepository.findByBookingDate(date);
    }

    // Получить будущие бронирования
    @GetMapping("/upcoming")
    public List<Booking> getUpcomingBookings() {
        return bookingRepository.findUpcomingBookings(LocalDate.now());
    }

    // Получить прошедшие бронирования
    @GetMapping("/past")
    public List<Booking> getPastBookings() {
        return bookingRepository.findPastBookings(LocalDate.now());
    }

    // Получить статистику
    @GetMapping("/stats")
    public ResponseEntity<?> getBookingStats() {
        try {
            List<Booking> allBookings = bookingRepository.findAll();

            Map<String, Object> stats = new HashMap<>();
            stats.put("totalBookings", allBookings.size());

            // Общая выручка
            double totalRevenue = allBookings.stream()
                    .mapToDouble(b -> b.getTotalPrice() != null ? b.getTotalPrice() : 0)
                    .sum();
            stats.put("totalRevenue", totalRevenue);

            // Уникальные клиенты
            long uniqueClients = allBookings.stream()
                    .map(Booking::getClientPhone)
                    .distinct()
                    .count();
            stats.put("uniqueClients", uniqueClients);

            // Средняя длительность
            double avgDuration = allBookings.stream()
                    .mapToInt(b -> b.getDurationHours() != null ? b.getDurationHours() : 0)
                    .average()
                    .orElse(0);
            stats.put("avgDuration", avgDuration);

            // Средний чек
            double avgCheck = allBookings.size() > 0 ? totalRevenue / allBookings.size() : 0;
            stats.put("avgCheck", avgCheck);

            // Самый популярный день
            Map<LocalDate, Long> bookingsByDate = allBookings.stream()
                    .collect(Collectors.groupingBy(Booking::getBookingDate, Collectors.counting()));

            if (!bookingsByDate.isEmpty()) {
                LocalDate busiestDate = bookingsByDate.entrySet().stream()
                        .max(Map.Entry.comparingByValue())
                        .map(Map.Entry::getKey)
                        .orElse(null);
                stats.put("busiestDate", busiestDate);
            }

            // Статистика по месяцам
            Map<String, Long> bookingsByMonth = allBookings.stream()
                    .collect(Collectors.groupingBy(
                            booking -> booking.getBookingDate().getMonth().toString(),
                            Collectors.counting()
                    ));
            stats.put("bookingsByMonth", bookingsByMonth);

            // Топ клиентов
            Map<String, Double> topClients = allBookings.stream()
                    .collect(Collectors.groupingBy(
                            Booking::getClientName,
                            Collectors.summingDouble(b -> b.getTotalPrice() != null ? b.getTotalPrice() : 0)
                    ))
                    .entrySet().stream()
                    .sorted(Map.Entry.<String, Double>comparingByValue().reversed())
                    .limit(5)
                    .collect(Collectors.toMap(Map.Entry::getKey, Map.Entry::getValue));
            stats.put("topClients", topClients);

            return ResponseEntity.ok(stats);

        } catch (Exception e) {
            Map<String, Object> errorResponse = new HashMap<>();
            errorResponse.put("error", true);
            errorResponse.put("message", "Ошибка получения статистики: " + e.getMessage());
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(errorResponse);
        }
    }

    // Удалить бронирование
    @DeleteMapping("/{id}")
    public ResponseEntity<?> deleteBooking(@PathVariable Long id) {
        try {
            if (!bookingRepository.existsById(id)) {
                Map<String, Object> errorResponse = new HashMap<>();
                errorResponse.put("error", true);
                errorResponse.put("message", "Бронирование с ID " + id + " не найдено");
                return ResponseEntity.status(HttpStatus.NOT_FOUND).body(errorResponse);
            }

            bookingRepository.deleteById(id);

            Map<String, Object> response = new HashMap<>();
            response.put("success", true);
            response.put("message", "Бронирование успешно удалено");
            response.put("deletedId", id);

            return ResponseEntity.ok(response);

        } catch (Exception e) {
            Map<String, Object> errorResponse = new HashMap<>();
            errorResponse.put("error", true);
            errorResponse.put("message", "Ошибка при удалении: " + e.getMessage());
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(errorResponse);
        }
    }

    // Проверить доступность времени
    @GetMapping("/check-availability")
    public ResponseEntity<?> checkAvailability(
            @RequestParam Long zoneId,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate date,
            @RequestParam String time) {

        try {
            // Преобразуем строку в LocalTime
            LocalTime localTime;
            try {
                String timeStr = time;
                if (timeStr != null && timeStr.length() == 5) {
                    timeStr = timeStr + ":00";
                }
                localTime = LocalTime.parse(timeStr);
            } catch (Exception e) {
                throw new RuntimeException("Неверный формат времени: " + time);
            }

            boolean isBooked = bookingRepository.isZoneBooked(zoneId, date, localTime);

            Map<String, Object> response = new HashMap<>();
            response.put("zoneId", zoneId);
            response.put("date", date);
            response.put("time", time);
            response.put("available", !isBooked);
            response.put("message", isBooked ? "Время занято" : "Время доступно");

            return ResponseEntity.ok(response);

        } catch (Exception e) {
            Map<String, Object> errorResponse = new HashMap<>();
            errorResponse.put("error", true);
            errorResponse.put("message", "Ошибка проверки доступности: " + e.getMessage());
            return ResponseEntity.badRequest().body(errorResponse);
        }
    }

    // Получить статистику за период
    @GetMapping("/stats/period")
    public ResponseEntity<?> getStatsForPeriod(
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate startDate,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate endDate) {

        try {
            List<Booking> bookings = bookingRepository.findBookingsBetweenDates(startDate, endDate);
            Double revenue = bookingRepository.getRevenueBetweenDates(startDate, endDate);

            Map<String, Object> stats = new HashMap<>();
            stats.put("startDate", startDate);
            stats.put("endDate", endDate);
            stats.put("totalBookings", bookings.size());
            stats.put("totalRevenue", revenue != null ? revenue : 0);
            stats.put("avgDailyBookings", bookings.size() / Math.max(1, endDate.toEpochDay() - startDate.toEpochDay() + 1));

            // Распределение по дням
            Map<LocalDate, Long> bookingsByDate = bookings.stream()
                    .collect(Collectors.groupingBy(Booking::getBookingDate, Collectors.counting()));
            stats.put("bookingsByDate", bookingsByDate);

            return ResponseEntity.ok(stats);

        } catch (Exception e) {
            Map<String, Object> errorResponse = new HashMap<>();
            errorResponse.put("error", true);
            errorResponse.put("message", "Ошибка получения статистики: " + e.getMessage());
            return ResponseEntity.badRequest().body(errorResponse);
        }
    }

    // Тестовый эндпоинт для проверки
    @GetMapping("/test")
    public ResponseEntity<?> testEndpoint() {
        Map<String, Object> response = new HashMap<>();
        response.put("status", "ok");
        response.put("message", "Сервер работает");
        response.put("timestamp", LocalDateTime.now());
        response.put("bookingsCount", bookingRepository.count());
        response.put("zonesCount", photoZoneRepository.count());
        return ResponseEntity.ok(response);
    }

    // Упрощенная версия для отладки
    @GetMapping("/simple")
    public ResponseEntity<?> getSimpleBookings() {
        try {
            List<Booking> bookings = bookingRepository.findAll();

            // Простой список без сложных преобразований
            List<Map<String, Object>> simpleList = new ArrayList<>();

            for (Booking booking : bookings) {
                Map<String, Object> map = new HashMap<>();
                map.put("id", booking.getId());
                map.put("clientName", booking.getClientName());
                map.put("bookingDate", booking.getBookingDate());
                map.put("bookingTime", booking.getBookingTime());
                map.put("totalPrice", booking.getTotalPrice());
                simpleList.add(map);
            }

            return ResponseEntity.ok(simpleList);

        } catch (Exception e) {
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR)
                    .body("Ошибка: " + e.getMessage());
        }
    }

    // DTO для запроса на создание бронирования
    public static class BookingRequest {
        private Long zoneId;
        private String clientName;
        private String clientPhone;
        private LocalDate bookingDate;
        private String bookingTime;
        private Integer duration;
        private String notes;

        // Геттеры и сеттеры
        public Long getZoneId() { return zoneId; }
        public void setZoneId(Long zoneId) { this.zoneId = zoneId; }

        public String getClientName() { return clientName; }
        public void setClientName(String clientName) { this.clientName = clientName; }

        public String getClientPhone() { return clientPhone; }
        public void setClientPhone(String clientPhone) { this.clientPhone = clientPhone; }

        public LocalDate getBookingDate() { return bookingDate; }
        public void setBookingDate(LocalDate bookingDate) { this.bookingDate = bookingDate; }

        public String getBookingTime() { return bookingTime; }
        public void setBookingTime(String bookingTime) { this.bookingTime = bookingTime; }

        public Integer getDuration() { return duration; }
        public void setDuration(Integer duration) { this.duration = duration; }

        public String getNotes() { return notes; }
        public void setNotes(String notes) { this.notes = notes; }
    }
}