package com.example.demo.controller;

import com.example.demo.model.PhotoZone;
import com.example.demo.repository.PhotoZoneRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.*;
import java.util.stream.Collectors;

@RestController
@RequestMapping("/api/zones")
@CrossOrigin(origins = {"http://localhost:63342", "http://localhost:8080"})
public class PhotoZoneController {

    @Autowired
    private PhotoZoneRepository photoZoneRepository;

    // GET: Получить все фотозоны
    @GetMapping
    public List<PhotoZone> getAllZones() {
        return photoZoneRepository.findAll();
    }

    // GET: Получить все фотозоны с сортировкой по цене (по возрастанию)
    @GetMapping("/sorted/price-asc")
    public List<PhotoZone> getAllZonesSortedByPriceAsc() {
        return photoZoneRepository.findByOrderByPricePerHourAsc();
    }

    // GET: Получить все фотозоны с сортировкой по цене (по убыванию)
    @GetMapping("/sorted/price-desc")
    public List<PhotoZone> getAllZonesSortedByPriceDesc() {
        return photoZoneRepository.findByOrderByPricePerHourDesc();
    }

    // GET: Найти фотозоны по названию
    @GetMapping("/search")
    public List<PhotoZone> searchZones(@RequestParam String query) {
        return photoZoneRepository.findByNameContainingIgnoreCase(query);
    }

    // GET: Найти фотозоны в ценовом диапазоне
    @GetMapping("/price-range")
    public List<PhotoZone> getZonesByPriceRange(
            @RequestParam Double minPrice,
            @RequestParam Double maxPrice) {
        return photoZoneRepository.findByPricePerHourBetween(minPrice, maxPrice);
    }

    // GET: Получить фотозону по ID
    @GetMapping("/{id}")
    public ResponseEntity<PhotoZone> getZoneById(@PathVariable Long id) {
        return photoZoneRepository.findById(id)
                .map(ResponseEntity::ok)
                .orElse(ResponseEntity.notFound().build());
    }

    // POST: Создать новую фотозону
    @PostMapping
    public ResponseEntity<PhotoZone> createZone(@RequestBody PhotoZone zone) {
        try {
            System.out.println("Получен POST запрос: " + zone);
            PhotoZone savedZone = photoZoneRepository.save(zone);
            System.out.println("Сохранено: " + savedZone);
            return ResponseEntity.status(HttpStatus.CREATED).body(savedZone);
        } catch (Exception e) {
            return ResponseEntity.status(HttpStatus.BAD_REQUEST).build();
        }
    }

    // PUT: Обновить фотозону
    @PutMapping("/{id}")
    public ResponseEntity<PhotoZone> updateZone(@PathVariable Long id, @RequestBody PhotoZone zoneDetails) {
        try {
            if (!photoZoneRepository.existsById(id)) {
                return ResponseEntity.notFound().build();
            }

            zoneDetails.setId(id);
            PhotoZone updatedZone = photoZoneRepository.save(zoneDetails);
            return ResponseEntity.ok(updatedZone);
        } catch (Exception e) {
            return ResponseEntity.status(HttpStatus.BAD_REQUEST).build();
        }
    }

    // DELETE: Удалить фотозону
    @DeleteMapping("/{id}")
    public ResponseEntity<?> deleteZone(@PathVariable Long id) {
        try {
            if (!photoZoneRepository.existsById(id)) {
                return ResponseEntity.status(HttpStatus.NOT_FOUND)
                        .body("Фотозона с ID " + id + " не найдена");
            }

            photoZoneRepository.deleteById(id);

            Map<String, Object> response = new HashMap<>();
            response.put("success", true);
            response.put("message", "Фотозона успешно удалена");
            response.put("deletedId", id);

            return ResponseEntity.ok(response);

        } catch (Exception e) {
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR)
                    .body("Ошибка при удалении: " + e.getMessage());
        }
    }

    // GET: Получить статистику по фотозонам
    @GetMapping("/stats")
    public ResponseEntity<?> getZoneStats() {
        try {
            List<PhotoZone> zones = photoZoneRepository.findAll();

            Map<String, Object> stats = new HashMap<>();
            stats.put("totalZones", zones.size());

            // Общая статистика по бронированиям
            long totalBookings = zones.stream()
                    .mapToLong(zone -> zone.getBookings() != null ? zone.getBookings().size() : 0)
                    .sum();
            stats.put("totalBookings", totalBookings);

            // Самая популярная фотозона
            Optional<PhotoZone> popularZone = zones.stream()
                    .max(Comparator.comparingInt(z -> z.getBookings() != null ? z.getBookings().size() : 0));
            
            if (popularZone.isPresent()) {
                Map<String, Object> popular = new HashMap<>();
                popular.put("id", popularZone.get().getId());
                popular.put("name", popularZone.get().getName());
                popular.put("bookingCount", popularZone.get().getBookings() != null ? popularZone.get().getBookings().size() : 0);
                stats.put("mostPopularZone", popular);
            }

            // Общая выручка от всех фотозон
            double totalRevenue = zones.stream()
                    .mapToDouble(zone -> {
                        if (zone.getBookings() == null) return 0;
                        return zone.getBookings().stream()
                                .mapToDouble(booking -> booking.getTotalPrice() != null ? booking.getTotalPrice() : 0)
                                .sum();
                    })
                    .sum();
            stats.put("totalRevenue", totalRevenue);

            // Средняя цена за час
            double avgPrice = zones.stream()
                    .mapToDouble(zone -> zone.getPricePerHour() != null ? zone.getPricePerHour() : 0)
                    .average()
                    .orElse(0);
            stats.put("avgPricePerHour", avgPrice);

            // Распределение по ценам
            List<Map<String, Object>> priceDistribution = zones.stream()
                    .collect(Collectors.groupingBy(
                            zone -> {
                                double price = zone.getPricePerHour() != null ? zone.getPricePerHour() : 0;
                                if (price < 1000) return "до 1000 ₽";
                                else if (price < 2000) return "1000-2000 ₽";
                                else if (price < 3000) return "2000-3000 ₽";
                                else return "более 3000 ₽";
                            },
                            Collectors.counting()
                    ))
                    .entrySet().stream()
                    .map(entry -> {
                        Map<String, Object> dist = new HashMap<>();
                        dist.put("priceRange", entry.getKey());
                        dist.put("count", entry.getValue());
                        return dist;
                    })
                    .collect(Collectors.toList());
            stats.put("priceDistribution", priceDistribution);

            // Зоны с наибольшим доходом
            List<Map<String, Object>> topRevenueZones = zones.stream()
                    .map(zone -> {
                        Map<String, Object> zoneStats = new HashMap<>();
                        zoneStats.put("id", zone.getId());
                        zoneStats.put("name", zone.getName());
                        zoneStats.put("pricePerHour", zone.getPricePerHour());

                        int bookingCount = zone.getBookings() != null ? zone.getBookings().size() : 0;
                        zoneStats.put("bookingCount", bookingCount);

                        double revenue = 0;
                        if (zone.getBookings() != null) {
                            revenue = zone.getBookings().stream()
                                    .mapToDouble(booking -> booking.getTotalPrice() != null ? booking.getTotalPrice() : 0)
                                    .sum();
                        }
                        zoneStats.put("revenue", revenue);

                        return zoneStats;
                    })
                    .sorted((a, b) -> Double.compare((Double) b.get("revenue"), (Double) a.get("revenue")))
                    .limit(5)
                    .collect(Collectors.toList());
            stats.put("topRevenueZones", topRevenueZones);

            return ResponseEntity.ok(stats);

        } catch (Exception e) {
            Map<String, Object> errorResponse = new HashMap<>();
            errorResponse.put("error", true);
            errorResponse.put("message", "Ошибка получения статистики: " + e.getMessage());
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).body(errorResponse);
        }
    }

    // GET: Получить детальную статистику по конкретной фотозоне
    @GetMapping("/{id}/stats")
    public ResponseEntity<?> getZoneDetailedStats(@PathVariable Long id) {
        return photoZoneRepository.findById(id)
                .map(zone -> {
                    Map<String, Object> stats = new HashMap<>();
                    stats.put("id", zone.getId());
                    stats.put("name", zone.getName());
                    stats.put("description", zone.getDescription());
                    stats.put("location", zone.getLocation());
                    stats.put("pricePerHour", zone.getPricePerHour());

                    if (zone.getBookings() != null) {
                        int bookingCount = zone.getBookings().size();
                        stats.put("bookingCount", bookingCount);

                        double totalRevenue = zone.getBookings().stream()
                                .mapToDouble(booking -> booking.getTotalPrice() != null ? booking.getTotalPrice() : 0)
                                .sum();
                        stats.put("totalRevenue", totalRevenue);

                        double avgBookingDuration = zone.getBookings().stream()
                                .mapToDouble(booking -> booking.getDurationHours() != null ? booking.getDurationHours() : 0)
                                .average()
                                .orElse(0);
                        stats.put("avgBookingDuration", avgBookingDuration);

                        // Статистика по дням недели
                        Map<String, Long> bookingsByDay = zone.getBookings().stream()
                                .collect(Collectors.groupingBy(
                                        booking -> booking.getBookingDate().toString(),
                                        Collectors.counting()
                                ));
                        stats.put("bookingsByDate", bookingsByDay);

                        // Уникальные клиенты
                        long uniqueClients = zone.getBookings().stream()
                                .map(booking -> booking.getClientPhone())
                                .distinct()
                                .count();
                        stats.put("uniqueClients", uniqueClients);
                    } else {
                        stats.put("bookingCount", 0);
                        stats.put("totalRevenue", 0);
                        stats.put("avgBookingDuration", 0);
                        stats.put("bookingsByDate", new HashMap<>());
                        stats.put("uniqueClients", 0);
                    }

                    return ResponseEntity.ok(stats);
                })
                .orElse(ResponseEntity.notFound().build());
    }

    // GET: Проверить доступность имени фотозоны
    @GetMapping("/check-name")
    public ResponseEntity<?> checkZoneName(
            @RequestParam String name,
            @RequestParam(required = false) Long excludeId) {

        boolean exists = photoZoneRepository.findByNameContainingIgnoreCase(name).stream()
                .anyMatch(zone -> !zone.getId().equals(excludeId) &&
                        zone.getName().equalsIgnoreCase(name));

        Map<String, Object> response = new HashMap<>();
        response.put("name", name);
        response.put("available", !exists);
        response.put("message", exists ? "Фотозона с таким названием уже существует" : "Название доступно");

        return ResponseEntity.ok(response);
    }
}