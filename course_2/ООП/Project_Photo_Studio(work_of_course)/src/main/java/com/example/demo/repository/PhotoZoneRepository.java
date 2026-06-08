package com.example.demo.repository;

import com.example.demo.model.PhotoZone;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.stereotype.Repository;

import java.util.List;

@Repository
public interface PhotoZoneRepository extends JpaRepository<PhotoZone, Long> {

    // Поиск по названию (регистронезависимый)
    List<PhotoZone> findByNameContainingIgnoreCase(String name);

    // Поиск по местоположению
    List<PhotoZone> findByLocationContainingIgnoreCase(String location);

    // Найти фотозоны в ценовом диапазоне
    List<PhotoZone> findByPricePerHourBetween(Double minPrice, Double maxPrice);

    // Сортировка по цене (по возрастанию)
    List<PhotoZone> findByOrderByPricePerHourAsc();

    // Сортировка по цене (по убыванию)
    List<PhotoZone> findByOrderByPricePerHourDesc();

    // Получить самые популярные фотозоны (по количеству бронирований)
    @Query("SELECT pz FROM PhotoZone pz LEFT JOIN pz.bookings b " +
            "GROUP BY pz.id ORDER BY COUNT(b) DESC")
    List<PhotoZone> findMostPopularZones();

    // Найти фотозоны без бронирований
    @Query("SELECT pz FROM PhotoZone pz WHERE pz.bookings IS EMPTY")
    List<PhotoZone> findZonesWithoutBookings();

    // Найти фотозоны с минимальной ценой
    @Query("SELECT pz FROM PhotoZone pz WHERE pz.pricePerHour = (SELECT MIN(pz2.pricePerHour) FROM PhotoZone pz2)")
    List<PhotoZone> findZonesWithMinPrice();

    // Найти фотозоны с максимальной ценой
    @Query("SELECT pz FROM PhotoZone pz WHERE pz.pricePerHour = (SELECT MAX(pz2.pricePerHour) FROM PhotoZone pz2)")
    List<PhotoZone> findZonesWithMaxPrice();
}