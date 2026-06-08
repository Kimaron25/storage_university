package com.example.demo.model;

import com.fasterxml.jackson.annotation.JsonFormat;
import com.fasterxml.jackson.annotation.JsonIgnoreProperties;
import jakarta.persistence.*;
import java.time.LocalDate;
import java.time.LocalTime;

@Entity
@Table(name = "bookings")
@JsonIgnoreProperties({"hibernateLazyInitializer", "handler"})
public class Booking {

    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Long id;

    @ManyToOne(fetch = FetchType.LAZY)
    @JoinColumn(name = "zone_id", nullable = false)
    @JsonIgnoreProperties({"bookings", "hibernateLazyInitializer", "handler"})
    private PhotoZone zone;

    @Column(name = "client_name", nullable = false)
    private String clientName;

    @Column(name = "client_phone", nullable = false)
    private String clientPhone;

    @Column(name = "booking_date", nullable = false)
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate bookingDate;

    @Column(name = "booking_time", nullable = false)
    @JsonFormat(pattern = "HH:mm")
    private LocalTime bookingTime;

    @Column(name = "duration_hours", nullable = false)
    private Integer durationHours;

    @Column(name = "total_price", nullable = false)
    private Double totalPrice;

    @Column(name = "created_at")
    private java.time.LocalDateTime createdAt;

    @Column(name = "notes")
    private String notes;

    public Booking() {
        this.createdAt = java.time.LocalDateTime.now();
    }

    public Booking(PhotoZone zone, String clientName, String clientPhone,
                   LocalDate bookingDate, LocalTime bookingTime,
                   Integer durationHours) {
        this();
        this.zone = zone;
        this.clientName = clientName;
        this.clientPhone = clientPhone;
        this.bookingDate = bookingDate;
        this.bookingTime = bookingTime;
        this.durationHours = durationHours;
        this.totalPrice = zone.getPricePerHour() * durationHours;
    }

    // Геттеры и сеттеры
    public Long getId() { return id; }
    public void setId(Long id) { this.id = id; }

    public PhotoZone getZone() { return zone; }
    public void setZone(PhotoZone zone) {
        this.zone = zone;
        if (zone != null && this.durationHours != null) {
            this.totalPrice = zone.getPricePerHour() * this.durationHours;
        }
    }

    public String getClientName() { return clientName; }
    public void setClientName(String clientName) { this.clientName = clientName; }

    public String getClientPhone() { return clientPhone; }
    public void setClientPhone(String clientPhone) { this.clientPhone = clientPhone; }

    public LocalDate getBookingDate() { return bookingDate; }
    public void setBookingDate(LocalDate bookingDate) { this.bookingDate = bookingDate; }

    public LocalTime getBookingTime() { return bookingTime; }
    public void setBookingTime(LocalTime bookingTime) { this.bookingTime = bookingTime; }

    public Integer getDurationHours() { return durationHours; }
    public void setDurationHours(Integer durationHours) {
        this.durationHours = durationHours;
        if (this.zone != null && durationHours != null) {
            this.totalPrice = this.zone.getPricePerHour() * durationHours;
        }
    }

    public Double getTotalPrice() { return totalPrice; }
    public void setTotalPrice(Double totalPrice) { this.totalPrice = totalPrice; }

    public java.time.LocalDateTime getCreatedAt() { return createdAt; }
    public void setCreatedAt(java.time.LocalDateTime createdAt) { this.createdAt = createdAt; }

    public String getNotes() { return notes; }
    public void setNotes(String notes) { this.notes = notes; }

    @Override
    public String toString() {
        return "Booking{" +
                "id=" + id +
                ", clientName='" + clientName + '\'' +
                ", clientPhone='" + clientPhone + '\'' +
                ", bookingDate=" + bookingDate +
                ", bookingTime=" + bookingTime +
                ", durationHours=" + durationHours +
                ", totalPrice=" + totalPrice +
                ", zone=" + (zone != null ? zone.getName() : "null") +
                '}';
    }
}