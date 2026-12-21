#pragma once

// Transcribed from the 2027 collection calendar of Pays de Saint Gilles Croix de Vie,
// Saint Hilaire de Riez, zone 2 (December 2026 to January 2028). Keep entries sorted by date.
// Keep labels short (about 20 characters) so they fit the right-hand column.
// Bins go out the evening before the collection date.

struct TrashCollection {
  int year;
  int month;
  int day;
  const char *bins;
};

static const char *const ORDURES = "Ordures ménagères";
static const char *const EMBALLAGES = "Emballages";

static const TrashCollection TRASH_SCHEDULE[] = {
    {2026, 12, 7, ORDURES},     {2026, 12, 9, EMBALLAGES},  {2026, 12, 21, ORDURES},   {2026, 12, 23, EMBALLAGES},
    {2027, 1, 4, ORDURES},      {2027, 1, 6, EMBALLAGES},   {2027, 1, 18, ORDURES},    {2027, 1, 20, EMBALLAGES},
    {2027, 2, 1, ORDURES},      {2027, 2, 3, EMBALLAGES},   {2027, 2, 15, ORDURES},    {2027, 2, 17, EMBALLAGES},
    {2027, 3, 1, ORDURES},      {2027, 3, 3, EMBALLAGES},   {2027, 3, 15, ORDURES},    {2027, 3, 17, EMBALLAGES},
    {2027, 3, 29, ORDURES},     {2027, 3, 31, EMBALLAGES},  {2027, 4, 12, ORDURES},    {2027, 4, 14, EMBALLAGES},
    {2027, 4, 26, ORDURES},     {2027, 4, 28, EMBALLAGES},  {2027, 5, 10, ORDURES},    {2027, 5, 12, EMBALLAGES},
    {2027, 5, 24, ORDURES},     {2027, 5, 26, EMBALLAGES},  {2027, 6, 7, ORDURES},     {2027, 6, 9, EMBALLAGES},
    {2027, 6, 21, ORDURES},     {2027, 6, 23, EMBALLAGES},  {2027, 7, 5, ORDURES},     {2027, 7, 7, EMBALLAGES},
    {2027, 7, 14, EMBALLAGES},  {2027, 7, 19, ORDURES},     {2027, 7, 21, EMBALLAGES}, {2027, 7, 28, EMBALLAGES},
    {2027, 8, 2, ORDURES},      {2027, 8, 4, EMBALLAGES},   {2027, 8, 11, EMBALLAGES}, {2027, 8, 16, ORDURES},
    {2027, 8, 18, EMBALLAGES},  {2027, 8, 25, EMBALLAGES},  {2027, 8, 30, ORDURES},    {2027, 9, 1, EMBALLAGES},
    {2027, 9, 13, ORDURES},     {2027, 9, 15, EMBALLAGES},  {2027, 9, 27, ORDURES},    {2027, 9, 29, EMBALLAGES},
    {2027, 10, 11, ORDURES},    {2027, 10, 13, EMBALLAGES}, {2027, 10, 25, ORDURES},   {2027, 10, 27, EMBALLAGES},
    {2027, 11, 8, ORDURES},     {2027, 11, 10, EMBALLAGES}, {2027, 11, 22, ORDURES},   {2027, 11, 24, EMBALLAGES},
    {2027, 12, 6, ORDURES},     {2027, 12, 8, EMBALLAGES},  {2027, 12, 20, ORDURES},   {2027, 12, 22, EMBALLAGES},
    {2028, 1, 3, ORDURES},      {2028, 1, 5, EMBALLAGES},   {2028, 1, 17, ORDURES},    {2028, 1, 19, EMBALLAGES},
    {2028, 1, 31, ORDURES},
};
